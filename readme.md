<img width="128" height="128" alt="icon_128" style="text-align:center" src="https://github.com/user-attachments/assets/6ed0496b-665d-403f-a50c-9c3fe725facd" />

# autogitpull

`autogitpull` scans a directory of Git repositories, pulls updates on a schedule
and shows progress either in an interactive TUI or with plain console output.

<img width="625" height="646" alt="image" src="https://github.com/user-attachments/assets/678db386-a9b8-4e39-9ae5-ef1ea762ae7d" />

[![Downloads](https://img.shields.io/github/downloads/supermarsx/autogitpull/total?style=flat-square&label=downloads)](https://github.com/supermarsx/autogitpull/releases)
[![Stars](https://img.shields.io/github/stars/supermarsx/autogitpull?style=flat-square&label=stars)](https://github.com/supermarsx/autogitpull/stargazers)
[![License](https://img.shields.io/github/license/supermarsx/autogitpull?style=flat-square)](license.md)
[![Tests](https://img.shields.io/github/actions/workflow/status/supermarsx/autogitpull/tests.yml?branch=main&style=flat-square&label=tests)](https://github.com/supermarsx/autogitpull/actions/workflows/tests.yml)

> **Released binary warning:** [v0.1.0](https://github.com/supermarsx/autogitpull/releases/tag/v0.1.0) predates the fast-forward safety check. A normal pull can move a clean branch off local-only commits. Use `--check-only` with that release. For scheduled updates, [build current `main`](docs/development.md#build-and-test) or use a build verified to contain the fix.

[![Download latest release](https://img.shields.io/badge/download-latest%20release-245A88?style=for-the-badge)](https://github.com/supermarsx/autogitpull/releases/latest)
[![Build from source](https://img.shields.io/badge/build-current%20main-2D6A4F?style=for-the-badge)](docs/development.md#build-and-test)
[![Documentation](https://img.shields.io/badge/read-documentation-50566E?style=for-the-badge)](https://supermarsx.github.io/autogitpull/)

## Quick start

Use the binary’s actual filename, or rename it to `autogitpull` (`autogitpull.exe` on Windows). The examples assume it is on your PATH.

```sh
# Check once without merging or resetting the working tree
autogitpull "/path/to/repos" --cli --single-run --check-only

# Watch and update from the terminal UI (fixed build only)
autogitpull "/path/to/repos"
```

On current `main`, normal pulls skip dirty repositories and preserve local-only commits. **`--force-pull` can discard both.** [Read the safety notes](docs/usage.md#before-automating-a-pull) before automating a pull.

## Documentation

- [User guide](docs/usage.md): configuration, repository rules, daemon mode, and usage examples
- [CLI reference](docs/cli_options.md): flags and defaults
- [Themes](docs/themes.md): TUI customization
- [Developer guide](docs/development.md): dependencies, builds, tests, and versioning

## Related projects

Shout-out to [repo-fresh](https://github.com/matt-lee-ltd/repo-fresh/blob/main/README.md#L107-L109) for mentioning autogitpull in its prior-art roundup. Check it out if you want a fast-forward-only scheduled Git refresher for macOS.

## Community

[Contributing](contributing.md) · [Code of conduct](code_of_conduct.md) · [Security](security.md) · [Report a bug or suggest a feature](https://github.com/supermarsx/autogitpull/issues/new/choose)

## License

[MIT](license.md). See [third-party licenses](licenses/).
