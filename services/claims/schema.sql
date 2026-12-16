-- The shared claim list: who is working on which function, until when.
CREATE TABLE IF NOT EXISTS contributors (
  name        TEXT PRIMARY KEY,          -- the name people sign in to the portal with
  secret_hash TEXT NOT NULL,             -- SHA-256 of the random secret the contributor's portal made
  created_at  INTEGER NOT NULL
);
CREATE UNIQUE INDEX IF NOT EXISTS contributor_name_key ON contributors (lower(replace(name, ' ', '')));
CREATE TABLE IF NOT EXISTS claims (
  id          TEXT PRIMARY KEY,          -- the portal's function id, e.g. pc_00436E80
  name        TEXT NOT NULL,
  claimed_at  INTEGER NOT NULL,
  expires_at  INTEGER NOT NULL
);
CREATE INDEX IF NOT EXISTS claims_by_name ON claims (name);
CREATE INDEX IF NOT EXISTS claims_by_expiry ON claims (expires_at);
