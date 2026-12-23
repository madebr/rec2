# Carmageddon 2, revisited

[![Discord Carmageddon server](https://badgen.net/badge/icon/discord?icon=discord&label)](https://discord.gg/f5StsuP)

This project attempts to document 1998's Carmageddon 2 by writing equivalent C code.

The goal is to create an implementation that works completely independent from the original game.

This will be done in two stages:
1. Matching the original: recreate the original executables as authentic as possible, duplicating as much as its behavior as possible, including bugs.
2. Add support for running the game on other platforms (desktop/mobile/console/...).
   We'd like rec2 to become the hub for all ports, so users don't have to hunt for ports in forks.

## Status

<a href="https://gist.githubusercontent.com/madebr/92b121cfd427c51b771fb614b4c893f4/raw/CARMA2_HW.html"><img width="32%" src="https://gist.githubusercontent.com/madebr/92b121cfd427c51b771fb614b4c893f4/raw/CARMA2_HW.svg" /></a>
<a href="https://gist.githubusercontent.com/madebr/92b121cfd427c51b771fb614b4c893f4/raw/CARMA2_SW.html"><img width="32%" src="https://gist.githubusercontent.com/madebr/92b121cfd427c51b771fb614b4c893f4/raw/CARMA2_SW.svg" /></a>
<a href="https://gist.githubusercontent.com/madebr/92b121cfd427c51b771fb614b4c893f4/raw/CARMA2_CHEAT.html"><img width="32%" src="https://gist.githubusercontent.com/madebr/92b121cfd427c51b771fb614b4c893f4/raw/CARMA2_CHEAT.svg" /></a>

## Requirements

- Carmageddon 2 game data (for sale at [gog.com](https://www.gog.com/en/game/carmageddon_2_carpocalypse_now) and [steam](https://store.steampowered.com/app/282030/Carmageddon_2_Carpocalypse_Now/))
- Visual C++ 5.0 SP3 (part of Visual Studio 97)

## Build requirements

- 32-bit x86 compiler:
  - MSVC 11.0 (Visual Studio 97 SP3) compiler for matching build, or
  - a modern MinGW or MSVC toolchain
- DirectX SDK: we need `ddraw`, `dinput`, `dsound` and `dxguid`.
  - MinGW provides these libraries out-of-the box
  - MSVC does not ship with a *DirectX SDK*: this [time-period correct version on archive.org](https://archive.org/details/MicrosoftDirectX7SDK) works perfect.
- [libtiff](https://libtiff.gitlab.io/libtiff/): this library is used to convert tiff images to BRender pixelmaps
- [zlib](https://zlib.net/): there is limited support for compressed textures

## Native Linux build

The SDL3 platform builds natively on Linux, as 32-bit x86 only: the game's structures and BRender's token lists assume 4-byte pointers.
Install a multilib C/C++ toolchain, CMake 3.25 or newer, Ninja, and the 32-bit development packages of [SDL3](https://libsdl.org/).
With `-DREC2_VENDORED=OFF`, also install 32-bit libtiff and zlib.
Point `SDL3_DIR` at the 32-bit SDL3 CMake package if CMake does not find it.

```sh
cmake -S . -B build/linux-i686 -G Ninja   -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/linux-i686.cmake   -DREC2_PLATFORM=SDL3 -DCMAKE_BUILD_TYPE=Debug
cmake --build build/linux-i686 --target rec2_hw
```

Run it from the game directory (the one containing `DATA/`).
The SDL3 platform renders with the `glrend` BRender driver, which needs desktop OpenGL 2.1 with framebuffer objects.

## Goals

- Exact same behavior as the original
- Matching binary
- Every single commit should compile and work: this enables `git-bisect` to search for regressions
- Get the game running on most platforms

## Target binaries

| Name         | version | Build timestamp     | size (bytes)    | Where to get?                                                                                                                                            |
|--------------|---------|---------------------|-----------------|----------------------------------------------------------------------------------------------------------------------------------------------------------|
| CARMA2_HW    | v1.02a  | 1998-11-30 18:25:11 | 2,680,320 bytes | [gog.com](https://www.gog.com/en/game/carmageddon_2_carpocalypse_now)/[steam](https://store.steampowered.com/app/282030/Carmageddon_2_Carpocalypse_Now/) |
| CARMA2_SW    | v1.02a  | 1998-11-30 19:02:21 | 2,656,768 bytes | [gog.com](https://www.gog.com/en/game/carmageddon_2_carpocalypse_now)/[steam](https://store.steampowered.com/app/282030/Carmageddon_2_Carpocalypse_Now/) |
| CARMA2_CHEAT | v1.01a  | 1998-11-07 18:35:26 | 2,714,112 bytes | [Road Reaction 2000](https://rr2000.cwaboard.co.uk/pc-files#c2)                                                                                          |

Checksums can be found in [`reccmp-project.yml`](/reccmp-project.yml)

## License

rec2 is licensed under the [MPL-2.0 (Mozilla Public License 2.0)](https://www.mozilla.org/en-US/MPL/)

Contributors are required to complete the steps shown in [CONTRIBUTING.md](/CONTRIBUTING.md#legal) .

## Credits

- [Stainles Games](https://www.stainlessgames.com/): the creators of the Carmageddon series
- The [Dethrace](https://github.com/dethrace-labs/dethrace/) project: Carmageddon 2 is a continuation of Carmageddon 1.
