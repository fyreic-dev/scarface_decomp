<!--
Use this PR for one focused code change, test, documentation update or research write-up.
For a portal JSON file, use a submission issue.
https://github.com/scarface-decomp/scarface_decomp/issues/new?template=01-submit-matches.yml
For automated PC batches, replace this template with the generated --pr-body output.
https://github.com/scarface-decomp/scarface_decomp/blob/main/docs/CONTRIBUTING.md#automated-pc-batches

For a decomp.me link, bug report, research lead or proposal, choose an issue form.
https://github.com/scarface-decomp/scarface_decomp/issues/new/choose
Discuss major changes to tools, verification or rules in an issue first.
-->

## What this changes

<!-- Explain the change and why it helps. Link the related issue if there is one. -->

## How I checked it

<!-- Give commands, results and skipped tests, or cite evidence for documentation and research.
For starter changes, include before/after results on the same sample and note regressions. -->

## Review checklist

<!-- Keep the items that apply. Run commands from the repository root. -->
- [ ] For tools, server or website changes, I ran `python -m pytest -q portal/tests` and reported the results above.
- [ ] For claimed matches, I ran `python portal/scripts/reverify_all.py` and checked for `VERIFIED` in `reports/reverify_report.md`.
- [ ] My reconstructed C++ uses no inline assembly, `_emit`, naked functions, section pragmas or numeric game addresses.
- [ ] I followed the [source rules](https://github.com/scarface-decomp/scarface_decomp/blob/main/docs/PROVENANCE.md). I excluded game and compiler files, raw byte dumps, leaked material and credentials.
- [ ] For information from another build, I used my own copy, checked it against Scarface and recorded it in `docs/CLEAN_ROOM.md`.
- [ ] If AI generated code or comments, I named the tool below and reviewed the output.

<!-- Name any AI tools used and briefly describe what they helped with. -->
