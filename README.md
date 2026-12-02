[[Українська](docs/README.ua-UA.md)] [[Русский](docs/README.ru-RU.md)]
# more-stickers

An application for Wayland-based Linux systems that allows you to display static or animated images (e.g gif, webp) as stickers on your desktop.

![Overlay Example](docs/screenshots/overlay_example.webp)

## How it works

The project consists of three main components: a configuration binary, a data feed, and an overlay for display purposes:
- `sticker-config`: a command-line utility used to set the currently active profile or for viewing standard project paths
- `sticker-feed`: an executable program that monitors the configuration directory, available profiles, and a state file; its primary function is to output a full JSON snapshot on each line to the `stdout` with every change; also it sends warnings to `stderr`
- `sticker-overlay`:  a simple script that launches **Quickshell** to read `Overlay.qml`, which in turn invokes the data feed and ultimately displays your stickers on the screen

## Quick start

1. [Install](#installation)
2. Put an image to the [stickers directory](#configurations-and-switching-profiles) (check your standard paths by using `sticker-config --paths`)
3. Write your first profile: `schemaVersion`, `stickers`, `id` and `source` (check the [spec.md](docs/spec.md) and [example_profile](docs/example_profile.json) for additional info)
4. Set the profile using `sticker-config --set-profile <your_profile.json>`
5. Launch `sticker-overlay`
6. Enjoy

## Requirements

**To run:**
- Wayland compositor with layer-shell support
- Quickshell
- Qt6 Core

**To build:**
- CMake 3.21+
- GCC 16+ compiler
- Qt6 dev packages

## Installation

### Prebuilt release (x86_64)

Built and tested on Fedora x86_64. Other distros: build from source (see below).

1. Install the [requirements](#requirements): **Quickshell** (see the [Quickshell site](https://quickshell.org) for your distro) and the **Qt6 Core** runtime (use your specific package manager, e.g `apt`, `dnf` etc.)
2. Download the `.tar.gz` (and optionally the `.sha256` file) from the [Releases page](https://github.com/GReiX-19/more-stickers/releases)
3. Optional, verify the download: `sha256sum -c more-stickers-<version>-Linux-x86_64.tar.gz.sha256`
4. Extract it into `~/.local`:
    ```sh
    mkdir -p ~/.local
    tar -xzf more-stickers-<version>-Linux-x86_64.tar.gz -C ~/.local
    ```
5. Check it works: `sticker-config --paths`. If the shell says "command not found", add `~/.local/bin` to your `PATH`

### Build from source
```sh
git clone https://github.com/GReiX-19/more-stickers.git
cd more-stickers
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
cmake --install build --prefix ~/.local
```
The option to build **tests** is also **enabled** by default; you can disable it by passing the argument `-DMRST_BUILD_TESTS=OFF` to the `cmake -S . -B build`.

## Configurations and switching profiles

You might ask: where are the profiles located, or what does a configuration file look like? It’s quite simple: you can find the specification and a sample configuration file in the `docs` folder. If you need to determine the specific paths for your system, run `sticker-config` with the `--paths` argument.  
You might occasionally want to switch profiles, for instance, depending on your mood. To do this, you can run `sticker-config` with the `--set-profile <file>` argument, where `<file>` is the name of your profile (including the `.json` extension, e.g `cat.json`).

## Status and limitations

- Sticker files that are added, removed or replaced while the overlay is running are not detected until the overlay restarts (is planned to be fixed)
- "first screen" is whatever the compositor lists first, which is the built-in display on a typical laptop but not guaranteed

I have further improvements in mind, for instance, adding some new configuration fields or building a user-friendly GUI application to make configuring files and switching between profiles easier without touching the terminal (still you will be able to bind your keys to the console commands).

## License

GPLv3 — see [LICENSE](LICENSE)