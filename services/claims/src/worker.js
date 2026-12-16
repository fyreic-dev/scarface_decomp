// The shared claim list for the Scarface decomp portal.
//
// Every contributor runs the portal on their own computer. This small service is the one place they all
// check before working on a function, so two people (or two AI agents) don't take the same one. It holds
// only names, function ids and times: no code, no game files, no compiler. Checking a match stays on each
// computer, and every submission is compiled again by a maintainer before it is merged.
//
//   GET  /v1/claims                      every live claim: {now, claims: [{id, name, expires_at}]}
//   GET  /v1/claims/<id>                 one function: {now, claim: {...} | null}
//   POST /v1/identity {name, secret, register}     prove a name without taking a function
//   POST /v1/claim    {id, name, secret, minutes}   take or renew a claim; 409 with the holder if taken
//   POST /v1/release  {id, name, secret}            give it back (also when it is matched)
//   GET  /v1/health
//
// A name belongs to whoever first used it with a secret (a random string the portal makes and keeps in
// portal/private/claims_secret.json); later requests under that name must bring the same secret.

const ID_RE = /^[a-z][a-z0-9]{0,15}_[0-9A-F]{8}$/;
const NAME_RE = /^[A-Za-z0-9][A-Za-z0-9 ._()'\-]{0,39}$/;
// Same comparison as SQLite for the portal's ASCII handles. Historic credits and aliases
// without a shared key stay reserved until a maintainer verifies the contributor.
const keyFor = name => name.toLowerCase().replaceAll(" ", "");
const reserved = new Set([
  "RRutherrfordd", "RRutherfordd", "RRutherrford", "dnb4ever", "NoahBPeterson",
  "xRostro", "fyreic", "lemiur",
].map(keyFor));
const locked = "That name is taken. Use the original spelling and PIN or choose a different name.";
const MIN_MINUTES = 5;
const MAX_MINUTES = 240;          // a claim lasts at most four hours unless renewed
const MAX_PER_NAME = 60;          // live claims one name may hold at once (a batch run holds one at a time)

const now = () => Math.floor(Date.now() / 1000);

function json(body, status = 200) {
  return new Response(JSON.stringify(body), {
    status,
    headers: {
      "content-type": "application/json; charset=utf-8",
      "access-control-allow-origin": "*",
      "access-control-allow-methods": "GET, POST, OPTIONS",
      "access-control-allow-headers": "content-type",
      "cache-control": "no-store",
    },
  });
}

async function sha256(text) {
  const buf = await crypto.subtle.digest("SHA-256", new TextEncoder().encode(text));
  return [...new Uint8Array(buf)].map((b) => b.toString(16).padStart(2, "0")).join("");
}

async function readBody(request) {
  const text = await request.text();
  if (text.length > 4096) throw new Error("too large");
  return text ? JSON.parse(text) : {};
}

async function checkName(db, name, secret, register = true) {
  if (typeof name !== "string" || !NAME_RE.test(name) || name !== name.trim()) return "Invalid contributor name.";
  if (typeof secret !== "string" || secret.length < 24 || secret.length > 200) return "Missing or short secret.";
  const hash = await sha256(secret);
  const key = keyFor(name);
  const find = () => db.prepare(
    "SELECT name, secret_hash FROM contributors WHERE lower(replace(name, ' ', '')) = ?1"
  ).bind(key).first();
  let row = await find();
  if (!row) {
    if (reserved.has(key) || /\((founder|owner|maintainer|admin)\)/.test(key))
      return "This name is reserved. Ask a maintainer to verify your previous work.";
    if (!register) return locked;
    // One atomic insert even on an older deployment without the expression index.
    await db.prepare("INSERT OR IGNORE INTO contributors (name, secret_hash, created_at) " +
      "SELECT ?1, ?2, ?3 WHERE NOT EXISTS " +
      "(SELECT 1 FROM contributors WHERE lower(replace(name, ' ', '')) = ?4)")
      .bind(name, hash, now(), key).run();
    row = await find();
  }
  return row && row.name === name && row.secret_hash === hash ? null : locked;
}

async function claim(db, body) {
  const { id, name, secret } = body;
  if (typeof id !== "string" || !ID_RE.test(id)) return json({ ok: false, error: "Unknown function id." }, 400);
  const bad = await checkName(db, name, secret);
  if (bad) return json({ ok: false, error: bad }, 403);
  const minutes = Math.max(MIN_MINUTES, Math.min(MAX_MINUTES, Number(body.minutes) || 30));
  const t = now();
  const held = await db.prepare("SELECT name, expires_at FROM claims WHERE id = ?1").bind(id).first();
  if (held && held.expires_at > t && held.name !== name) {
    return json({ ok: false, error: `Claimed by ${held.name}.`, holder: held.name, expires_at: held.expires_at, now: t }, 409);
  }
  if (!held || held.name !== name) {
    const live = await db.prepare("SELECT COUNT(*) AS n FROM claims WHERE name = ?1 AND expires_at > ?2").bind(name, t).first();
    if (live && live.n >= MAX_PER_NAME) {
      return json({ ok: false, error: `You already hold ${live.n} claims; release some first.` }, 429);
    }
  }
  const expires = t + minutes * 60;
  // Take it only if it is still free, expired or already ours: two people pressing Claim at once can't both win.
  const res = await db.prepare(
    "INSERT INTO claims (id, name, claimed_at, expires_at) VALUES (?1, ?2, ?3, ?4) " +
    "ON CONFLICT(id) DO UPDATE SET name = excluded.name, claimed_at = excluded.claimed_at, expires_at = excluded.expires_at " +
    "WHERE claims.expires_at <= ?3 OR claims.name = excluded.name"
  ).bind(id, name, t, expires).run();
  if (!res.meta || res.meta.changes !== 1) {
    const now2 = await db.prepare("SELECT name, expires_at FROM claims WHERE id = ?1").bind(id).first();
    return json({ ok: false, error: `Claimed by ${now2 ? now2.name : "someone"}.`, holder: now2 && now2.name,
                  expires_at: now2 && now2.expires_at, now: t }, 409);
  }
  return json({ ok: true, id, name, expires_at: expires, now: t });
}

async function release(db, body) {
  const { id, name, secret } = body;
  if (typeof id !== "string" || !ID_RE.test(id)) return json({ ok: false, error: "Unknown function id." }, 400);
  const bad = await checkName(db, name, secret);
  if (bad) return json({ ok: false, error: bad }, 403);
  await db.prepare("DELETE FROM claims WHERE id = ?1 AND name = ?2").bind(id, name).run();
  return json({ ok: true, id, now: now() });
}

async function list(db) {
  const t = now();
  // Expired claims are cleared as a side effect of reading, so the table stays small.
  await db.prepare("DELETE FROM claims WHERE expires_at <= ?1").bind(t).run();
  const rows = await db.prepare("SELECT id, name, expires_at FROM claims ORDER BY id").all();
  return json({ now: t, claims: rows.results || [] });
}

export default {
  async fetch(request, env) {
    const url = new URL(request.url);
    const db = env.DB;
    try {
      if (request.method === "OPTIONS") return json({ ok: true });
      if (request.method === "GET" && url.pathname === "/v1/health") return json({ ok: true, now: now(), identity: 1 });
      if (request.method === "POST" && url.pathname === "/v1/identity") {
        const { name, secret, register } = await readBody(request);
        const bad = await checkName(db, name, secret, register === true);
        return bad ? json({ ok: false, error: bad }, 403) : json({ ok: true, name });
      }
      if (request.method === "GET" && url.pathname === "/v1/claims") return await list(db);
      if (request.method === "GET" && url.pathname.startsWith("/v1/claims/")) {
        const id = decodeURIComponent(url.pathname.slice("/v1/claims/".length));
        if (!ID_RE.test(id)) return json({ ok: false, error: "Unknown function id." }, 400);
        const row = await db.prepare("SELECT id, name, expires_at FROM claims WHERE id = ?1 AND expires_at > ?2").bind(id, now()).first();
        return json({ now: now(), claim: row || null });
      }
      if (request.method === "POST" && url.pathname === "/v1/claim") return await claim(db, await readBody(request));
      if (request.method === "POST" && url.pathname === "/v1/release") return await release(db, await readBody(request));
      return json({ ok: false, error: "Not found." }, 404);
    } catch (e) {
      return json({ ok: false, error: "Bad request." }, 400);
    }
  },
};
