# Contributing to SoundBoardTTY

Thanks for your interest! 🎉

## Workflow

> [!IMPORTANT]
> Please **open a pull request** — don't push directly to `main`.

1. Fork the repo and create a branch: `git checkout -b feat/my-feature`
2. Make your changes and check that the project still builds and runs:
   ```sh
   ./dependencies.sh       # first time only
   make re                 # must build without warnings
   ./sbtty                 # try the interface
   ./sbtty --help          # and the command line
   ```
3. Optional: check the code style with `make coding-style` (needs `clang-format` and the Epitech checker `mango`).
4. Commit following the convention below.
5. Open a pull request describing **what** you changed and **why**.

## Commit convention

This project uses [Conventional Commits](https://www.conventionalcommits.org/):

```
<type>(<optional scope>): <short description>
```

| Type       | Use for                                   |
| ---------- | ----------------------------------------- |
| `feat`     | a new feature                             |
| `fix`      | a bug fix                                 |
| `docs`     | documentation only                        |
| `style`    | formatting, no code change                |
| `refactor` | code change that is neither fix nor feat  |
| `perf`     | performance improvement                   |
| `test`     | adding or fixing tests                    |
| `build`    | Makefile, install scripts, dependencies   |
| `chore`    | tooling, config                           |

Examples:

```
feat(tui): add a confirmation before deleting a sound
fix(cli): crash when the sound file is missing
docs(readme): update screenshots
```

## Reporting a bug

Open an issue with steps to reproduce, what you expected and what happened.
