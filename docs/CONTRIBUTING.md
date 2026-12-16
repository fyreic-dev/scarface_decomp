# Contributing to scarface_decomp

Thanks for helping. This is a community project and every contribution counts, whether it is one
5-byte function, a better name or a page of notes. The goal is C++ that compiles to the game's exact
machine code, so the one thing that matters is the compiler's verdict. New here? Follow the
[quick start](../README.md#quick-start-no-experience-needed) first, keep [GLOSSARY.md](GLOSSARY.md) open for
the words this project uses, and ask anything in #help on
[Discord](https://discord.gg/azvrtGBvau).

By contributing you agree to license your work under the [GPL-3.0-or-later](../LICENSE) (see
[LEGAL.md](LEGAL.md)) and to follow [PROVENANCE.md](PROVENANCE.md), which covers where code and names
may come from and how AI tools may be used.

## Issue or pull request?

**Use an issue to send a match, report a problem or discuss an idea.** You can contribute a match without making a fork.

- **Portal matches.** Press **Submit your work**, then use the portal's **New GitHub issue** button or the
  [submission form](https://github.com/scarface-decomp/scarface_decomp/issues/new?template=01-submit-matches.yml). Keep the prefilled title or use `Submission: YourHandle`.
  Attach the downloaded `.json` file to the issue body. The maintainer dashboard looks for the title prefix
  and attachment. A maintainer imports the file, recompiles the functions and credits accepted matches.
- **Automated PC batches.** Tools can [send one submission PR per batch](#automated-pc-batches) without a browser.
  Choose one route per batch so the same matches don't arrive twice.
- **100% on decomp.me.** [Send the scratch link](https://github.com/scarface-decomp/scarface_decomp/issues/new?template=02-decomp-me.yml) with the PC address and your public handle.
  A maintainer will check the function in the portal.
- **Bug reports.** [Report a bug](https://github.com/scarface-decomp/scarface_decomp/issues/new?template=03-bug.yml) with steps, expected results and what happened.
- **Ideas and research leads.** [Start a discussion in an issue](https://github.com/scarface-decomp/scarface_decomp/issues/new?template=04-proposal.yml).
  Link related work and explain your evidence. Open an issue first for major changes to tools, verification or rules.

**Use a [pull request](https://github.com/scarface-decomp/scarface_decomp/compare) when you have files ready to review.** Examples include a starter fix
with a regression test, a documentation correction or a research write-up with sources. Choose **compare across forks**
if your branch is on a fork. Target `main`, keep the PR focused on one change and link the relevant issue.
Explain how you checked the change, including skipped tests. If AI generated code or comments, name the tool
and confirm you reviewed its output. Follow [PROVENANCE.md](PROVENANCE.md).

Keep PINs, tokens, game files, raw byte dumps, compiler files and leaked material out of issues and pull requests.

## Automated PC batches

Keep using the [shared claims service](../services/claims/README.md) before starting work. Once your
matches verify, open one ready PR against `main` with a title starting with `Submission:`. Its only
change must be adding `submissions/batch.json`. Use the version 1 portal export with PC matches and
their inline notes. Use a submission issue for exports containing separate descriptions, names or revisions.

Start a fresh branch from the project's current `main` in a clean clone of your fork. This Bash example
uses a signed-in GitHub CLI, your fork as `origin` and the project as `upstream`. Set `bundle` to your export.

```bash
set -e
bundle="$HOME/Downloads/your-submission.json"
owner=$(gh api user --jq .login)
branch="submission-$(date -u +%Y%m%d-%H%M%S)"
git fetch upstream main
git switch -c "$branch" FETCH_HEAD
mkdir -p submissions
cp "$bundle" submissions/batch.json
python portal/scripts/import_issues.py --pr-body submissions/batch.json > .git/batch-body.md
git add -- submissions/batch.json
git commit -m "Submit PC batch for portal verification" -- submissions/batch.json
git push origin "$branch"
gh pr create --repo scarface-decomp/scarface_decomp --base main --head "$owner:$branch" \
  --title "Submission: $owner PC batch (import only)" --body-file .git/batch-body.md
```

The description starts with a fenced `text` block containing the SHA-256 of the exact file bytes,
the number of matches and one sorted `pc:0xXXXXXXXX` key per line. Keep that block intact. Add any
notes or AI disclosure after a blank line. Regenerate it if the file changes. The helper checks the
format offline. It does not verify code or upload anything.

### Reviewing a batch PR

The dashboard and the default issue importer still handle issue attachments only. On your trusted
checkout of `main`, preview the PR by number. Leave the contributor's branch on GitHub.

```sh
python portal/scripts/import_issues.py --pr NUMBER
```

Review the changes, address list and digest. The preview prints the command for the reviewed file.
With your portal running, use that command to recompile the matches under their contributors' names.

```sh
python portal/scripts/import_issues.py --pr NUMBER --sha256 DIGEST --import --comment
```

A changed digest requires a fresh review. The optional `--comment` posts results through the signed-in
GitHub CLI and records the file hash. Only reports from repository owners, organization members or
collaborators mark a PR batch as handled. Use `--again` to retry a reported file. Resolve any failures,
publish accepted matches with **Submit your work**, then **close the PR without merging**.
Only the portal records matches. Batch JSON stays out of `main`.

## The usual way: the portal

1. Start the portal: double-click `START_PORTAL.bat` (Windows) or run `sh start_portal.sh`
   (macOS, Linux). It opens http://localhost:8085.
2. **Sign in** with your contributor name and a private PIN of at least 8 characters. New here?
   Your first sign-in reserves an available name on the shared claim list. Capitalization and spaces
   can't be used to take another person's name. On a new computer use the original spelling and PIN.
   The portal sends a derived key to the service. Your PIN stays on your computer.
   If your name is reserved or you've forgotten your PIN, ask a maintainer to check your earlier work.
   Keep your PIN and private files to yourself. Deleting local files won't reset a shared name.
3. **Claim** a function from the queue. The **Workbench** lists the PC game, the project's only target for now
   (the Xbox, prototype and PS2 matches are archived: [reports/archive/](../reports/archive/README.md)). New here? Choose **Good first functions** above the list: small
   ones with a head start (a look-alike already matched, matched before, or named), with the reason shown.
   **Described by the specs** lists the ones whose job is already written down in `docs/cleanroom`.
   Claims are checked with everyone else's on the shared claim list ([services/claims](../services/claims/README.md)),
   so nobody works on a function someone else holds: those show as claimed "(elsewhere)". Working with an AI
   agent? [MCP.md](MCP.md) sets up the portal as tools for it.
   A claim is a timed lease, from 15 minutes for tiny functions to
   2 hours for large ones; only you can submit or cancel it while it lasts.
4. **Write the C++** in the editor. It starts with C++ written from the function's own machine code,
   with calls and globals already named for their addresses; for many small functions it matches as it is.
   * **decomp.me** (the backup when the compiler isn't installed or is acting up) opens the function on [decomp.me](https://decomp.me) with the same compiler
     (`msvc7.1`, platform *Windows (9x/NT)*) and our flags, filed under the [Scarface preset](https://decomp.me/preset/266).
     Its score updates as you type. Calls and
     globals show up as `_sub_XXXXXXXX` / `_DAT_XXXXXXXX`; declare them `extern "C"` with that name
     (`extern "C" int DAT_007A1234;`) and the names match. At 100%, paste the code back into the
     portal. Later clicks reopen the same scratch.
   * **AI**: you can also draft it with your own AI key. The key goes from your browser through the portal to the provider; the portal never
     stores or logs it, and the browser keeps it only for the session unless you tick "Remember key".
     **Have Claude Pro or Max?** That plan includes Claude Code, so Claude can match functions for you with no
     API key and no API credits: see [Using a Claude Pro or Max plan](#using-a-claude-pro-or-max-plan-no-api-key-needed).
     **No key, or rather not pay?** **Copy AI prompt** (above the editor) works with any free chat app (ChatGPT,
     Claude, Gemini, Copilot): paste the prompt there, paste the C++ it gives back into the editor and press
     **Compile & Verify**. **Match the easy ones** needs no AI at all. Free keys exist too: OpenRouter's
     `openrouter/free` model (a small number of free requests a day) and Google AI Studio's free tier for Gemini,
     or run a model on your own computer with Ollama.
   * **What it does**: under the function's name, say in one plain-English line what the function does
     ("Turns the car's headlights on or off"). It is saved with your match and leads the function's page on
     the website, so people who don't read C++ can follow along. A careful guess is fine; say so. You can
     add or improve the line for any rebuilt function later: type it and press **Save**, then Submit your work.
5. **Compile & Verify** (`Ctrl+Enter`). You get the matched byte count and a per-byte diff. When it
   matches, it is recorded in `reports/verified_registry.json` under your handle and the generated
   files are rewritten. If the function has look-alikes (same machine code, other addresses; the
   queue shows "+N look-alikes"), the portal then tries your code on each of them in the background
   and credits you for every one that matches exactly. Pick those first: one match can count many times.
   Before you start on the small ones by hand, press **Match the easy ones** once: with no AI, the portal
   compiles its own draft for every open function and records the ones that already match. What is left
   is what needs a person.
   A function that differs from a matched one only in numbers (a member a few bytes further on, another
   size or count) is not a look-alike in that sense, and the portal does not try it. One command does:
   `python portal/scripts/near_lookalikes.py` lists every such open function and says which ones match
   with the numbers changed (a dry run); with `--write` it leaves the matches in `reports/to_submit/`
   for `submit_matches.py`. Worth running after a batch of new matches.
6. If you stop, **Cancel & Save** keeps your best partial attempt for the next person.
7. **Submit your work** when you're done for now (the red button in the sidebar; the workbench reminds you
   when you have new matches). Nothing is lost if you close the portal first: every match is saved on your
   computer the moment it verifies. Submitting packs the matches that are not on GitHub yet into one file
   (it goes to your Downloads folder); post it in #help on [Discord](https://discord.gg/azvrtGBvau) or attach
   it to a [submission issue](https://github.com/scarface-decomp/scarface_decomp/issues/new?template=01-submit-matches.yml). A maintainer imports it, the portal compiles every function again, and each exact
   match is added under your name.

The compiler comes from Microsoft's free Visual C++ Toolkit 2003 installer, `VCToolkitSetup.exe`. Microsoft no
longer offers it, but the Internet Archive keeps [a copy](https://archive.org/details/microsoft-visual-c-toolkit-2003): put it in the
project folder and the portal sets it up the first time it starts ([README](../README.md#the-compiler)).

No compiler installed, or it's acting up? You can still do steps 1 to 4 with decomp.me. Post the 100% decomp.me link in a
[verification issue](https://github.com/scarface-decomp/scarface_decomp/issues/new?template=02-decomp-me.yml) or in #help on [Discord](https://discord.gg/azvrtGBvau), and a maintainer verifies it with the portal and credits you.

### Publishing as a maintainer

The default portal has no maintainers. On your private computer, use the loopback address and set
`SCARFACE_MAINTAINERS` to your already registered shared name before starting the portal.
Sign in with the original PIN. The name displayed before sign-in is only a suggestion.
Use a clone on `main` tracking `origin/main`
with Git push access to the project. Choose **Submit your work → Publish to GitHub**. No issue is needed
for your own work. This publishes all saved changes in the portal, including any imported submissions.
The portal regenerates the website data and the source listings from the same registry before it pushes.
Local credits include unpublished work. The public site shows published credits after GitHub updates.

**Download JSON** saves a copy without pushing. If you're on a development branch, download there and
use **Import a submission** in your main clone. The portal recompiles each function, credits the original
author and lists any failures. Publish from that clone. If a push failed after the commit, fix Git access
and choose **Publish to GitHub** again.

### Working from the dashboard

**My matches** shows your credits across builds, the PC subtotal and your new matches awaiting
publication. Search by name or address. The sidebar's pending count also includes other people's
imports, names, descriptions and revisions on this computer.

On a personal portal bound to `127.0.0.1`, you can set `SCARFACE_DEFAULT_HANDLE` to prefill the
editable name field. Sign in normally. To verify your own prepared proposals, set
`SCARFACE_READY_FOLDER` to the absolute path of a folder containing trusted `pc_XXXXXXXX.cpp` files
before starting the portal. Use the same headers as `portal/scripts/submit_matches.py`.
**Verify proposals** claims each function in turn and compiles the file on disk. The portal checks
the full function length, bytes and references. It skips recorded functions, leaves the files intact
and shows failed checks for retry. Stop after any file. Publishing is a separate action.

For terminal use, `python portal/scripts/submit_matches.py --keep --publish` asks before publishing.
Review the pending count, which includes earlier work. Press Enter to keep everything local.

### Reviewing GitHub submissions

The maintainer dashboard checks open submission issues on startup and every ten minutes. Use
**Refresh** to check again. **Verify & import** reads attached files oldest issue first. The portal
recompiles new functions, keeps their contributors' credit and skips already recorded addresses.

- **Verify locally** leaves the issues open and provides comments you can paste after review.
- **Verify & report on GitHub** is available with a GitHub sign-in on this computer. It posts results
  and closes fully accepted issues. If any function fails, the file stays available for retry.
  Review **Last results** for details. Successful matches stay saved locally.
- **Submit your work** publishes the saved changes. Neither verification option pushes them.

Run `python portal/scripts/import_issues.py` to preview files in a terminal. With the portal running,
add `--import --comment` to import and comment on completed files. A fingerprint in the comment
lets future imports skip the file.

**Announcing new matches on Discord** (maintainers): after each push, the portal can post the new matches,
the progress and three good first functions to a Discord channel. In Discord, open *Server Settings >
Integrations > Webhooks*, make a webhook for the channel and copy its URL; then either set the environment
variable `SCARFACE_DISCORD_WEBHOOK` to it, or save it as `portal/private/discord_webhook.txt` (that folder is
never committed). Treat the URL like a password. The first push after setting it up only notes what is
already matched; posts start with the next new match. Anyone can also follow
[`feed.xml`](https://scarface-decomp.pages.dev/feed.xml), an Atom feed of new matches, with a feed reader or a
Discord feed bot.

### Something not working?

Run this in the project folder (`python3` on macOS and Linux):

```
python portal/doctor.py
```

It checks Python, Git, your game files (and whether each is the accepted version), the compiler (with a
one-line test compile), the portal's port and whether decomp.me answers, and says how to fix each problem.
It changes nothing. Asking for help? `python portal/doctor.py --share` prints the same without your user name
or folders, ready to paste into #help on Discord. `START_PORTAL` runs a quick version every time it starts and
shows only what needs fixing.

**A PC function whose Xbox twin is already matched** opens with the Xbox C++ as its starting code, with the
Xbox addresses already renamed to the PC's (from the function pairing and the order of the calls and globals in
the two functions). The comment at the top lists any address it couldn't place. What is left is the PC build's
own differences: x87 floating point instead of SSE, exception frames, and what each build inlined.

**When the portal itself breaks**, it shows a box in the corner with the error and three buttons: see whether
it is already reported on GitHub, report it (a new GitHub issue opens with everything filled in; you add one
line about what you were doing and press Submit), or copy it for #help on Discord. Nothing is sent unless you
do that. Folder names and your user name are taken out first, and each report is also kept in
`portal/private/portal_errors.log` on your computer. The same bug gets the same id (`[portal 1a2b3c4d]`) on
every computer, so a quick search finds an existing report.

### Updating

**The portal updates itself.** `START_PORTAL.bat` (or `start_portal.sh`) checks GitHub before it starts the
portal and brings in everything new: other people's matches, names and descriptions, and newer versions of
the portal. While the portal runs, it checks again every half hour; when GitHub has something new, a gold
**Update** pill appears in the top bar. Click it, then **Update now**. Pressing **Submit your work** also
updates first, so a maintainer's push isn't turned away because GitHub moved on.

Nothing saved on your computer is lost. Your matches, names and descriptions that aren't on GitHub yet are
merged with GitHub's, one function at a time. If GitHub changed a function that you changed too, GitHub's
version is kept, and the portal says so. Every file it replaces is copied first to
`portal/private/update_backups/`; it keeps the last five. When the update changes the portal's own code, it
asks you to start the portal again.

It stops and changes nothing when it can't do this safely, and tells you why:
- you edited a file by hand that GitHub changed too (the portal names it: save your copy, then run
  `git pull`);
- your folder has commits GitHub doesn't have;
- GitHub can't be reached (it tries again later);
- another program (the portal, an editor, a virus scanner) has a file open that it would replace. Run
  `update_portal.py` with the portal closed, or use the portal's **Update** button: run by hand while the
  portal is running, it doesn't update.

If git stops partway, every file is put back as it was, your registry first, and the registry is checked
against the copy taken before. A file that can't be put back (still held open) is named, with where its copy
is, and the portal puts it back itself the next time it starts or updates. Your unsent matches are never
dropped: if an update would lose any of them, it stops before changing anything.

To update by hand, or just to see whether there is anything new:

    python portal/scripts/update_portal.py            # update now
    python portal/scripts/update_portal.py --check    # only say what's new

Set `SCARFACE_NO_AUTO_UPDATE=1` to turn automatic updates off. Plain `git pull` still works when you
haven't matched anything since your last update. Don't download a fresh ZIP over your folder or replace it:
anything not yet on GitHub would be lost. If you must, copy `reports/verified_registry.json` out first and
put it back afterwards.

### Downloaded the ZIP?

A ZIP download has no `.git` folder, so the Sync button can't push from it. To connect it once, open a
terminal (PowerShell on Windows) in the project folder and run:

```bash
git init -b main
git remote add origin https://github.com/scarface-decomp/scarface_decomp.git
git fetch origin
git reset origin/main
git branch --set-upstream-to=origin/main
```

`git reset origin/main` leaves your files exactly as they are; afterwards `git status` lists only what
you changed. Do this with a fresh download: files older than GitHub's would show up as changes.

## Using a Claude Pro or Max plan (no API key needed)

API credits and a Claude subscription are billed separately, and you only need one of them. Claude Code is
included with Claude **Pro** and **Max**: it uses your plan's usage limits, the same ones your Claude chats
use, and costs nothing extra ([Anthropic's help article](https://support.claude.com/en/articles/11145838)).
The free plan doesn't include Claude Code; on it, use **Copy AI prompt** in the portal instead (above).

Everything below is typed in **PowerShell** on Windows (Start menu, type *PowerShell*). Never type `claude`
or a command into the portal's web page.

### Part 1: the project (once)

1. **Get the project.** Download [scarface-setup.bat](https://scarface-decomp.pages.dev/scarface-setup.bat)
   and double-click it. It installs Python and Git if they are missing, puts `scarface_decomp` on your
   Desktop and starts the portal. **Close the portal window it opens** for now.
2. **Add the game.** Put `Scarface.exe` from the PC game, **US**, updated with the official **US 1.00.2**
   patch, in `scarface_decomp\binaries\`. Run the patch on the installed game first: a patch file in
   `binaries` on its own changes nothing. Other regions' patches (UK, EU, D2D) are not accepted.
3. **Add the compiler.** Put your own `VCToolkitSetup.exe` (Visual C++ Toolkit 2003) in `binaries\` too.
4. **Check everything,** with the portal closed:

   ```powershell
   cd $HOME\Desktop\scarface_decomp
   python portal\doctor.py
   ```

   Fix each line marked FIX until it says *All good*. NOTE lines are optional. If it says *Something else is
   using port 8085*, an old portal is still running: close its window and run it again.
5. **Start the portal and sign in.** Double-click `START_PORTAL.bat` (it opens http://localhost:8085) and
   sign in with a name and a PIN of at least 8 characters. The first sign-in creates your account. Remember
   both, and keep the PIN to yourself: don't paste it in a chat or show it on a stream.

### Part 2: Claude Code (once)

6. **Install Claude Code:**

   ```powershell
   irm https://claude.ai/install.ps1 | iex
   ```

   It shows nothing while it downloads; wait for *Installation complete*.
7. **Make `claude` work in PowerShell.** If the installer says the folder *is not in your PATH*, or
   `claude --version` says *not recognized*, run these two lines once:

   ```powershell
   [Environment]::SetEnvironmentVariable("Path", [Environment]::GetEnvironmentVariable("Path","User") + ";$env:USERPROFILE\.local\bin", "User")
   $env:Path += ";$env:USERPROFILE\.local\bin"
   ```

   `claude --version` should now print a version number.
8. **Check that no API key is set.** `echo $env:ANTHROPIC_API_KEY` must print nothing. If it prints a key,
   Claude Code uses it and you pay for API usage: remove it from your environment variables (Windows:
   search *environment variables* in Settings) and open a new PowerShell window.
9. **Log in with your plan.** In the project folder, start Claude:

   ```powershell
   cd $HOME\Desktop\scarface_decomp
   claude
   ```

   Pick a theme (Enter is fine), choose to log in with your **Claude account (subscription)**, not an API
   or Console account, and sign in in the browser with your Pro or Max account. Say **Yes** when it asks
   whether you trust the folder. Then type `/exit`.
10. **Connect Claude to the portal.** With the portal running, in the project folder, run this with your
    portal name and PIN **exactly as you sign in** (keep the quotes; they matter when your name has spaces
    or brackets):

    ```powershell
    claude mcp add scarface-decomp -e "SCARFACE_USER=YourName" -e "SCARFACE_PIN=YourPin" -- python portal/mcp_server.py
    ```

    Typed it wrong? `claude mcp remove scarface-decomp -s local`, then add it again.
11. **Check the connection:** `claude mcp list` should show `scarface-decomp ... ✔ Connected`. If it
    doesn't, check that the portal is running.

### Part 3: every time you help

12. Start the portal (`START_PORTAL.bat`) and leave it open.
13. In PowerShell: `cd $HOME\Desktop\scarface_decomp`, then `claude`.
14. Paste:

    > Read AGENTS.md and follow it. You are a writing session: never open or search for leaked source.
    > Use the scarface-decomp tools: take the next PC function with `next_function`, `claim` it, read it with
    > `get_function`, and `compile` until it says MATCH, then `save_and_release`. Do about 10 functions, then
    > tell me how many matched and leave a note on any you gave up on.

    Approve each tool the first time Claude asks. Every MATCH is recorded under your name on your computer.
15. When you're done, press **Submit your work** in the portal and post the file it makes in the Discord or
    a [submission issue](https://github.com/scarface-decomp/scarface_decomp/issues/new?template=01-submit-matches.yml). A maintainer adds your matches under your name.

**Making your plan's usage last.** Pro has a five-hour limit and a weekly limit, shared with your Claude chats.
* Work in short batches (about 10 functions), and start a new `claude` session for each batch rather than
  keeping one long one going: a long session re-reads everything it has done so far.
* Stick to small functions and to *Good first functions*: they match in a few tries.
* Let Claude give up on a function after a few failed tries and note it, instead of spending your limit on
  the last byte or two. Someone else may know the trick.

**Know someone on Max?** Max subscribers can send a limited number of guest passes: a free 7-day trial of
Claude, Claude Code included ([guest passes](https://support.claude.com/en/articles/12875061)). Handy for
trying this before paying for anything.

## Without the portal

```bash
python portal/verify.py my_func.cpp --va 0x006E7EB0 --bin pc --show-diff
```

To add a function to a hand-written file in `reconstructed_src/`, declare the method with its address
in a comment and define it out of line:

```cpp
class DriveThread {
public:
    virtual void vfunc_00();   // PC VA 0x006E7EB0 (11 B)
};

void DriveThread::vfunc_00() {
    ResolveDescA(m_pDesc08);
}
```

Then run `python portal/scripts/reverify_all.py` and check `reports/reverify_report.md` before opening a
pull request. Pull requests that raise the count without the registry agreeing will not be merged.

If you change the tools, the server or the page, also run the tests (`pip install pytest playwright`):

```bash
python -m pytest -q portal/tests
```

Tests that need the compiler or the game files skip themselves when those are missing. With both in
place they include a run of the real portal on a throwaway copy of the repository.
`python portal/tools/mock_portal_api.py` serves the page with fake data for front-end work.

## Checking that everything still holds

Three scripts check the project's output on your own computer, and change nothing:

    python portal/scripts/recheck_matches.py            # 300 recorded matches compiled again (--all: every one)
    python portal/scripts/check_exports.py              # every cutscene and map area made once, for Blender
    python portal/scripts/check_prop_order.py extracted/game_files/PC   # props whose entries and controllers disagree

The first needs the compiler (`portal/tools/msvc71`) and says whether each match still comes out byte for
byte; it writes `work/recheck_matches.md`. The second needs your copied game files and writes
`extracted/blender/<version>/export_check.md`: what could not be made, whose model or face is missing,
which props could not be placed. Run them after updating the project; the numbers should not go down.

## Reports that say what to take next

Six tools read only your own copies of the programs and write tables under `reports/` (addresses, the
game's own class names and chunk ids; no game bytes):

    python portal/tools/triage.py xb                  # unmatched functions, best first (triage_xb.json)
    python portal/tools/pairing.py xb proto           # each function's twin in the other build (pairing_*.json)
    python portal/scripts/port_twins.py reports/pairing_xb_pc.json   # carry verified matches over to their byte twins
    python portal/scripts/port_twins.py --locate      # ...and to wherever the same source compiles to in the PC game
    python portal/tools/folds.py                      # one body shared by several classes (folded_functions.json)
    python portal/tools/loader_registry.py            # which class reads which .p3d chunk (loader_registry.json)
    python portal/tools/script_commands.py --json     # every script command and its handler (script_bindings.json)
    python portal/tools/chunk_dispatch.py             # which child chunks each loader handles (chunk_dispatch.json)
    python portal/tools/fields.py                     # every class's script fields: name, type, offset, setter (fields.json)
    python portal/tools/fields.py --bin pc            # the same from the PC program, with its own offsets (fields_pc.json)

and one more prints, without writing anything, the GPU's vertex programs as assembly:

    python portal/tools/vertex_programs.py [0x45E3D0]  # the 16 programs, or one of them

`triage_*.json` is the place to start: a function whose twin in another build is already matched comes
first (port that C++, then rename), then folded bodies (one match counts for every class that shares it),
then small functions without floating point or many struct fields. Run `pairing.py` before `triage.py`
after new matches, so the twins are current. The official PC file keeps most of its code encrypted: with
it alone only about a tenth can be read, so pairing and triage cover that part; with the accepted
protection-removed copy beside it ([GAME_VERSIONS.md](GAME_VERSIONS.md#the-pc-games-encrypted-code)) they
cover all of it.

## Rules

* **Only the compiler decides.** No estimates, no "close enough", no counting partial matches.
* **Plain C++.** No `__asm`, `_emit`, `__declspec(naked)`, section or segment pragmas, `#pragma comment`
  or byte arrays standing in for code. The verifier rejects them.
* **No 2006 addresses as numbers.** Name globals by address instead: `extern "C" char DAT_00439DA4;`
  and `&DAT_00439DA4`. Rename them properly once you know what they are.
* **Keep the game's behaviour on `main`**, bugs included. Fixes belong in modding forks or behind a
  clearly named option.
* **US versions only.** Matches count only against the accepted files: the US PC `Scarface.exe` 1.00.2
  (and, while they are archived, nothing else: the Xbox and prototype files are only read for help). Other regions, the
  unpatched PC 1.00 and edited files are refused as the file a match is checked against (they are fine to study). See [docs/GAME_VERSIONS.md](GAME_VERSIONS.md).
* **No game files, no compiler files** in commits, issues or chat: `binaries/` and `portal/tools/msvc71/`
  are ignored on purpose. CI (`portal/scripts/check_repo.py`) rejects them.
* **Bigger changes** to the tools, the verifier or the rules: open an issue first so they can be
  discussed.

## Tips for medium and large functions

For small ones, and for any line that will not match: [COMPILER_NOTES.md](COMPILER_NOTES.md) lists which C++
spelling gives which instructions with this compiler, the families that repeat, and what to skip.

Read the code generation notes in [docs/METHODOLOGY.md](METHODOLOGY.md#5-code-generation-notes-measured-with-131003052).
Most near misses come from:

* the return type (`void` vs returning a call's result changes how the stack is cleaned up);
* field types and offsets (instruction widths come from the types);
* a vtable slot that is off by one or more;
* a member call that is really a free function, or the other way round;
* a helper that the compiler inlined, such as a lock's `AddRef`.
