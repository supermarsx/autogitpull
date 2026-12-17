# Contributing to AutoGitPull

This is a maintainer-led project. Bug reports, docs fixes, and focused patches are welcome. [@supermarsx](https://github.com/supermarsx) decides the project's direction and what merges. A patch can work and still not be a change the project wants to maintain. You can always fork under the [MIT license](license.md).

## Start with the problem

- Check [existing issues](https://github.com/supermarsx/autogitpull/issues) first. Use a disposable checkout, start with `--check-only`, and give the version, OS, the invocation, and the expected and actual output. Security issues go through the [security policy](security.md).
- Small corrections can go straight to a focused PR against `main`. Open an issue first for new features, dependencies, broad refactors, or changes to pull safety, scheduling, scanning, or release behavior.
- Follow the [build and test guide](docs/development.md#build-and-test). Say what passed locally or in CI and what you could not verify. Keep unrelated formatting out of the patch.

## Changes that touch repositories

Use disposable clones and local remotes for regressions. For changes that affect Git operations, check dirty, ahead, behind, and diverged states as relevant; never ask a reporter to try `--force-pull` on an important checkout. For performance claims, report the fixture, operation, repo count, timing and memory where relevant, and the exact set of repositories found. A local scan is not a network fetch benchmark.

Remove credentials and personal information from logs, screenshots and fixtures. Follow the [code of conduct](code_of_conduct.md).
