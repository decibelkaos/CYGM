# CYGM

Project rules for Claude Code. The master rules in
`C:\Projects\MASTER_RULES.md` also apply.

## Stay in sync with GitHub (universal rule, 2026-11-29)

This project lives at `C:\Projects\CYGM` as a clone of
`github.com/decibelkaos/CYGM`, and the two must stay identical:

- Pull before you start: `git fetch`, then `git pull --ff-only`.
- Commit and push each finished unit of work. Leave no uncommitted changes,
  unpushed commits, or stashes behind.
- If local and GitHub have diverged, merge or rebase and report what
  conflicted. Never force-push or `reset --hard` to make them match.

Full rule: Part 14 of `C:\Projects\MASTER_RULES.md`.
