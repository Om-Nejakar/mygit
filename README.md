# mygit

A simple version control system built from scratch in C++, inspired by Git. This is a learning project that recreates the core ideas behind Git — repository initialization, staging, committing, and viewing history — using plain files and folders instead of Git's internal object model.

> **Work in progress.** This project is under active development. Core commands work, but the implementation is intentionally simplified and many standard Git features are not built yet. Expect changes to the file formats and command behavior as the project evolves.

## What it does right now

`mygit` currently supports four commands, run through the compiled `mygit.exe` binary:

| Command | What it does |
|---|---|
| `init` | Creates a `.vs_store` directory (this project's equivalent of Git's `.git` folder) and drops a starter `README.md` inside it. |
| `add <file>` | Copies the given file's contents into a `.vs_store/staged` directory, preserving the file's relative path. |
| `commit -m "<message>"` | Appends the commit message and a timestamp to `.vs_store/commit.txt`. |
| `log` | Reads and prints the contents of `.vs_store/commit.txt`, showing the commit history. |

### Example usage

```bash
mygit init
mygit add test.txt
mygit commit -m "first commit"
mygit log
```

## How it works under the hood

- **No content-addressable storage yet** — unlike real Git, files aren't hashed into blobs/trees/commits. `add` just copies the raw file into a staging folder.
- **Commits are a flat log** — `commit` appends a line (message + timestamp) to a single `commit.txt` file rather than creating snapshots or commit objects with parent pointers.
- **No diffing or restoring** — there's currently no way to see what changed between commits or check out an older version of a file.

## Project structure

```
mygit/
├── main.cpp              # CLI entry point — parses commands and dispatches
├── init.cpp               # init_repository() — sets up .vs_store
├── add.cpp                 # add() — stages a file
├── commit.cpp              # commit() — records a commit message + timestamp
├── log.cpp                 # view_commit_history() — prints commit.txt
├── mygit.exe                # compiled binary
├── test.txt / backend_testing/  # sample files used for manual testing
```

## Not implemented yet

These are known gaps, roughly in the order they'd likely be tackled next:

- [ ] `status` command (show staged / unstaged / untracked files)
- [ ] Actual snapshotting of file content per commit (currently only the message + timestamp are stored, not the file state)
- [ ] `diff` between commits or working directory
- [ ] `checkout` / restoring a previous version of a file
- [ ] Branching and merging
- [ ] Hashing content (e.g. SHA-based object IDs like real Git)
- [ ] Ignoring files (`.gitignore`-style)
- [ ] Remote support (push/pull/clone)
- [ ] Proper error handling and input validation across commands

## Building from source

The project is plain C++ with no external dependencies. Compile all source files together, for example:

```bash
g++ main.cpp init.cpp add.cpp commit.cpp log.cpp -o mygit
```

## Status

This is an early-stage personal project for learning how version control systems work internally. Core add/commit/log flow is functional end-to-end, but the storage model, error handling, and feature set are still evolving.
