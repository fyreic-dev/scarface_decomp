# The shared claim list

Every contributor runs the portal on their own computer. This small service is the one place every
portal (and every AI agent using `portal/mcp_server.py`) checks before working on a function, so two people
can't take the same one. It runs on Cloudflare's free plan next to the website.

It holds only names, function ids and times. No code, no game files and no compiler: matching is still
checked on each computer, and every submission is compiled again by a maintainer before it is merged.

| Request | What it does |
|---|---|
| `POST /v1/identity {name, secret, register}` | confirm a shared name without claiming a function. Only an explicit true can register a new name. |
| `GET /v1/claims` | every live claim: `{now, claims: [{id, name, expires_at}]}` |
| `GET /v1/claims/<id>` | one function's claim, or `null` |
| `POST /v1/claim {id, name, secret, minutes}` | take or renew a claim (5 to 240 minutes); `409` with the holder if someone else has it |
| `POST /v1/release {id, name, secret}` | give it back |

A name belongs to the secret that first used it. The same check covers sign-in, claims and releases.
Capitalization and spaces cannot create a second account. Use the original spelling to sign in.
The Worker reserves historical credits without a key and the role labels. To recover a name, a
maintainer must verify the contributor through a previous contribution and their original account.
Never ask for a PIN or a private file. New public sign-ins require the shared service.

The portal makes the secret from the person's name and
portal PIN (PBKDF2; the PIN itself is never sent), so the same person claims from any computer with nothing
to copy. The last secret that worked is kept in `portal/private/claims_secret.json` (never committed) and
tried next only after the local PIN has passed, so a name first used before secrets came from the PIN
still works on that computer. A new installation cannot borrow this key to register another PIN.

Limits: a claim lasts at most four hours unless it is renewed (the portal renews it while you work), and
one name holds at most 60 functions at once.

## Deploying it (once, by a maintainer)

You need a Cloudflare account (the one that hosts the website) and Node.js.

The easy way: double-click `SETUP_CLAIM_LIST.bat` in the repository folder (or run
`node services/claims/deploy.mjs`). It signs you in, makes the database and its tables, deploys, and writes
the address into `portal/claims_service.json`. By hand, the same steps are:

```
cd services/claims
npx wrangler login
npx wrangler d1 create scarface-claims
```

The last command prints a `database_id`. Put it in `wrangler.toml` in place of
`REPLACE_WITH_THE_ID_WRANGLER_PRINTS`, then:

```
npx wrangler d1 execute scarface-claims --remote --file=schema.sql
npx wrangler deploy
```

`wrangler deploy` prints the service's address, something like
`https://scarface-claims.<your-account>.workers.dev`. Put it in `portal/claims_service.json`:

```json
{ "url": "https://scarface-claims.<your-account>.workers.dev" }
```

Commit that file. From then on every portal that pulls uses the shared list. With no address there, or when
the service can't be reached, the portal works as before, on its own.

## Testing

```
npm test
```

runs the Worker against an in-memory SQLite stand-in for D1 (Node 22 or newer).
