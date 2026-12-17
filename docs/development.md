# Developer guide

## Build requirements

This tool relies on [libgit2](https://libgit2.org/) together with
`yaml-cpp`, [nlohmann/json](https://github.com/nlohmann/json), `zlib` and
[Catch2](https://github.com/catchorg/Catch2) for testing. CMake fetches and
builds these third-party libraries automatically through `FetchContent`, so a
supported compiler plus CMake ≥ 3.20 and Git are the only prerequisites for a
standard build. The legacy helper scripts `scripts/install_deps.sh`
(Linux/macOS) and `scripts/install_deps.bat` (Windows) now simply verify that
those tools are available on your `PATH`.

If you prefer to provide system packages manually, follow the optional
instructions below.

### Installing libgit2 on Linux

```
sudo apt-get update && sudo apt-get install -y libgit2-dev     # Debian/Ubuntu
sudo yum install -y libgit2-devel                              # RHEL/Fedora
```

### Installing libgit2 on Windows

#### MSVC (Visual Studio)

Use [vcpkg](https://github.com/microsoft/vcpkg):

```
git clone https://github.com/microsoft/vcpkg
cd vcpkg && bootstrap-vcpkg.bat
vcpkg\vcpkg install libgit2
```

Ensure the resulting `installed` folder is on your `LIB` and `INCLUDE`
paths when compiling with `compile-cl.bat`.

#### MinGW

Run `scripts/install_libgit2_mingw.bat` to build libgit2 and yaml-cpp natively
with MinGW. The script installs the static libraries and headers under the
`libs` directory and also downloads the header-only `nlohmann-json` library to
complete the dependencies.

`scripts/compile-cl.bat` expects a vcpkg installation while `scripts/compile.bat` uses the
library produced by `scripts/install_libgit2_mingw.bat` and will call it
automatically if `libs/libgit2_install` is missing. When linking with MinGW,
additional Windows system libraries are required. `scripts/compile.bat` now attempts
to install MinGW through Chocolatey if `g++` is not found and already
includes `winhttp`, `ole32`, `rpcrt4` and `crypt32` so that the build
succeeds without manual tweaks.

## Building

### One-liner cross-platform build

Prefer CMake directly, but for convenience single-file wrappers are provided:

```bash
# Python wrapper (Linux/macOS/Windows)
python3 scripts/build.py                 # Release build into ./build
python3 scripts/build.py --config Debug  # Debug build
python3 scripts/build.py --test          # Build + run tests (ctest)

# Shell wrapper (Linux/macOS) — delegates to Python if present
bash scripts/build.sh --config RelWithDebInfo -j 8

# PowerShell wrapper (Windows)
pwsh -File scripts/build.ps1 -Config Release -Test
```

All wrappers only invoke CMake/CTest (no custom build logic). On Windows,
run from Developer PowerShell (or any shell with CMake in PATH).

### Using the provided scripts

Run `make` (Linux/macOS), `scripts/compile.bat` (MinGW) or `scripts/compile-cl.bat` (MSVC) to
build the project. `scripts/compile.bat` invokes `scripts/install_libgit2_mingw.bat` when
`libgit2` is missing. All helper scripts place the resulting executable in the `dist/`
directory as `dist/autogitpull` (or `dist/autogitpull.exe` on Windows).
For an extra-small Windows binary run `scripts/compile-compress.bat` which
reuses `compile.bat` with size optimizations and then compresses the result
with UPX.

The repository also ships with `scripts/compile.sh` for Unix-like environments which
will attempt to install a C++ compiler if one isn't present. Windows users get
`scripts/compile.bat` (MinGW) and `scripts/compile-cl.bat` (MSVC) along with
`scripts/install_deps.bat`, `scripts/install_libgit2_mingw.bat` and `scripts/run.bat`.
The dependency installers remain for backwards compatibility but only perform
basic tool checks now that CMake manages third-party libraries internally.

Clean up intermediate files with `make clean`. Dedicated cleanup scripts are also
available under `scripts/` as `scripts/clean.sh` (Unix-like systems) and `scripts/clean.bat`
(Windows) to remove the generated binary, object files and the `build` and `dist` directories.

### Debug builds for leak analysis

The scripts `scripts/compile-debug.sh`, `scripts/compile-debug.bat` and `scripts/compile-debug-cl.bat`
compile the program with AddressSanitizer and debug information enabled. They
produce `dist/autogitpull_debug` (or `dist/autogitpull_debug.exe` on Windows). Use these
builds when running leak detection tools:

```bash
scripts/compile-debug.sh      # Linux/macOS
scripts/compile-debug.bat       # MinGW
scripts/compile-debug-cl.bat    # MSVC
```

### Manual compilation

If you prefer to build without the helper scripts, the following commands show
the bare minimum required to compile the program.

On Linux with `g++`:

```bash
g++ -std=c++20 autogitpull.cpp git_utils.cpp tui.cpp logger.cpp \
    $(pkg-config --cflags libgit2) \
    $(pkg-config --static --libs libgit2 2>/dev/null || pkg-config --libs libgit2) \
    -pthread -o dist/autogitpull
```

On macOS with `clang++`:

```bash
clang++ -std=c++20 autogitpull.cpp git_utils.cpp tui.cpp logger.cpp $(pkg-config --cflags --libs libgit2) -pthread -o dist/autogitpull
```

macOS builds automatically fall back to the header-only implementation
`include/thread_compat.hpp` when the system libc++ lacks `std::jthread`.

On Windows with MSVC's `cl`:

```batch
cl /std:c++20 /EHsc /MT /Ipath\to\libgit2\include autogitpull.cpp git_utils.cpp tui.cpp logger.cpp ^
    /link /LIBPATH:path\to\libgit2\lib git2.lib /Fedist\autogitpull.exe
```

These commands mirror what the scripts do internally.

### Building with CMake

Alternatively, configure the project with the bundled presets:

```bash
cmake --preset release -DCMAKE_EXE_LINKER_FLAGS_RELEASE=-s
cmake --build --preset release -j
# optional install
cmake --install build/release/$(uname)-$(uname -m) --prefix /usr/local
```

The resulting executable will appear in the preset's binary directory
(`build/release/<platform>`). Use `cmake --preset rolling` and `cmake --build
--preset rolling` to create a `RelWithDebInfo` build that matches the
rolling-release pipeline.

### Running tests

Unit tests use [Catch2](https://github.com/catchorg/Catch2) together with the
core dependencies handled by CMake's `FetchContent` flow, so no manual
installation is required for standard builds. After configuring the project,
run `ctest`:

```bash
make test
```

This command generates a `build` directory (if missing), compiles the tests and
executes them through CMake's `ctest` driver.

### Leak test

To run the memory leak regression test you need both the `valgrind` tool and the
`libgit2-dev` package installed. After building the tests with `make test`, run:

```bash
valgrind ./build/memory_leak_test
```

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

autogitpull uses a rolling release model. Each push to the `main` branch
triggers the CI workflow that tags the commit with a date-based string such as
`2025.07.31-1`. The `--version` flag prints this tag so the program is always
identified by the latest CI release.

