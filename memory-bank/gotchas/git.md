---
Type: Context
---

## Running git commands
- always run git commands sequentially to prevent data races. Ensure commands have completed before trusting the reported status.

## NEVER destroy uncommitted work - 8 Dec 2026 incident
- **`git checkout -- <paths>`, `git restore`, `git clean -f/-fd`, `git reset --hard`, `git stash` erase uncommitted changes with no undo.** Measured 8 Dec 2026: a `winqor_devices` implementation session misused git and wiped its own uncommitted files (the registry library, the devices scaffold, the test harness, and phase-1/2 sources); only plan-file cursor bumps and orphan debris survived. The whole working tree was reverted to HEAD (`D163`, `docs/agent/decisions/D163.md`) and the implementation restarts from the committed plan state.
- Rule: never run a destructive git command unless the user explicitly asks for it. Commit at every closed item instead - the plan cursors are the recovery mechanism, and uncommitted work is one `git clean` from being gone.
- Before any git command that could touch the working tree, ask: is the work I am about to discard committed? If not, commit it first (or ask the user), never discard it.

## `git log` opens a pager and the command never returns
- **Always `git --no-pager log ...` (or `git -c core.pager=cat log ...`)**
  `git log -5 --format='%h %ad %s' --date=short` over this repo stayed running past 300 seconds, so the tool auto-proceeded and returned only a partial subject dump while the pager kept the process alive. Measured 13 Nov 2026 at the U2 close, where the LATER `git status --short` in the same batch read cleanly and made the partial log look like a finding. Lead every git batch with `--no-pager`.

## CRLF conversion warnings eat the lines you are trying to read
- **`git diff` / `git add` on this repo prints warnings BEFORE the numbers; capture the value, do not read the block**
  `git diff --shortstat` and `git add -A` each printed `warning: in the working copy of 'memory-bank/productContext.md', LF will be replaced by CRLF the next time Git touches it` twice, pushing the `N files changed` line down into the middle-truncated part of the response. `$a = git diff --shortstat HEAD; 'staged=' + $a` printed only the line wanted. Measured 13 Nov 2026: the warning-carrying files are the memory-bank record `.md` files (`productContext.md`, `projectbrief.md`). A `.gitattributes` line (`*.md text eol=crlf`) makes those record diffs quiet AND stable, which is why they belong in the commit at all.
