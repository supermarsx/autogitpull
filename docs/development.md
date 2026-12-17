---
title: Developer guide
---
# Developer guide

## Requirements

- CMake 3.20 or newer, Git, and a C++20 compiler. On Windows, use
  Visual Studio 2022 and Developer PowerShell for an MSVC build.
- The default build downloads and builds its pinned dependencies, including
  libgit2, yaml-cpp, nlohmann/json, and Catch2. On Linux, install the OpenSSL
  development package with static libraries (for example, `libssl-dev`
  on Debian/Ubuntu). The bundled libgit2 build uses platform HTTPS
  backends on Windows and macOS.
- Python 3 is needed only for the optional build and maintenance scripts.
  See [script notes](https://github.com/supermarsx/autogitpull/blob/main/scripts/README.md) for legacy helpers.

## Build and test

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
```

The same commands work in Developer PowerShell. If selecting MSVC explicitly,
add `-G "Visual Studio 17 2022"` to the configure command. Single-config
generators put the executable in the build directory; Visual Studio normally
puts it under `build/Release/`.

The [build wrapper](https://github.com/supermarsx/autogitpull/blob/main/scripts/build.py) can run the same sequence:

```sh
python3 scripts/build.py --config Release --test
```

On Windows use `py -3` in place of `python3` if needed. To build with debug
symbols, use a separate build directory and replace `Release` with
`Debug` (or `RelWithDebInfo`). The [CMake presets](https://github.com/supermarsx/autogitpull/blob/main/CMakePresets.json) also
provide `release` and `rolling` configurations.

### Icon generation

Run `scripts/generate_icons.sh` (Linux/macOS) or `scripts/generate_icons.bat`
(Windows) to create platform icons from `graphics/icon.png`. If ImageMagick's
`magick` command is missing, the Unix script attempts to install the
`imagemagick` package using `apt`, `dnf`, or `yum`. Windows relies on
`winget` to install ImageMagick automatically. Windows builds embed the
generated `icon.ico` and macOS uses `icon.icns`.

## Linting

The project uses `clang-format` and `cpplint` (configured via `CPPLINT.cfg`) to
enforce a consistent code style. Run `make lint` before committing to ensure
formatting and style rules pass:

```bash
make lint
```

The CI workflow also executes this command and will fail on formatting or lint errors.

Install `cpplint` via your preferred package manager (e.g. `pipx install
cpplint` or `brew install cpplint`) if it is not already available.

### Status labels

When the program starts, each repository is listed with the **Pending** status
until it is checked for the first time. Once a scan begins the status switches
to **Checking** and later reflects the pull result.

### Versioning

The release workflows are separate from regular [CI](https://github.com/supermarsx/autogitpull/actions).
A successful test or build job is not proof that a release was published.
Use the [Releases page](https://github.com/supermarsx/autogitpull/releases) for
published versions and run `autogitpull --version` to identify a local binary.
