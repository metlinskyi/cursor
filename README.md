# hello-cli

Cross-platform C++ Hello World command-line app with native installers for
Windows, Linux, and macOS.

```text
Hello, World from Linux!
```

## Requirements

- CMake 3.16 or newer
- A C++17 compiler (MSVC, Apple Clang, GCC, or Clang)

Installer extras:

| Platform | Installer | Extra tools |
| --- | --- | --- |
| Windows | NSIS setup `.exe` and `.zip` | [NSIS](https://nsis.sourceforge.io/) |
| Linux | `.deb`, `.rpm` (if `rpmbuild` is present), `.tar.gz` | `dpkg-dev`; `rpm` for RPM |
| macOS | `.pkg` and `.tar.gz` | Xcode command-line tools |

## Build and run

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build --build-config Release --output-on-failure
```

Then run the binary:

- Linux / macOS: `./build/hello`
- Windows: `.\build\Release\hello.exe`

## Create installers

From the repo root:

```bash
# Linux and macOS
bash scripts/package.sh
```

```powershell
# Windows (PowerShell)
.\scripts\package.ps1
```

Packages land in `build/`:

- Windows: `hello-cli-1.0.0-win64.exe` (NSIS) and `.zip`
- Linux: `hello-cli_1.0.0_amd64.deb`, optional `.rpm`, and `.tar.gz`
- macOS: `hello-cli-1.0.0-Darwin.pkg` and `.tar.gz`

## Install

**Windows** — run the NSIS installer. It copies `hello.exe` and adds it to `PATH`. Uninstall from Settings → Apps.

**Debian / Ubuntu**

```bash
sudo dpkg -i build/hello-cli_1.0.0_amd64.deb
hello
sudo dpkg -r hello-cli
```

**Fedora / RHEL** (when an RPM was produced)

```bash
sudo rpm -i build/hello-cli-1.0.0-*.rpm
hello
sudo rpm -e hello-cli
```

**macOS**

```bash
sudo installer -pkg build/hello-cli-1.0.0-Darwin.pkg -target /
hello
```

The macOS package installs to `/usr/local/bin/hello`.

GitHub Actions builds all three platform installers on every push; download them from the workflow artifacts.
