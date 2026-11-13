# PrBoom (Doom) for ESP32 emulators

The Doom engine of esp-box-emu: [PrBoom](https://prboom.sourceforge.net/) (by way of prboom-go), with esp-box-emu's changes. `data/` holds `prboom.wad` (the engine's own resources) and the shareware `doom1.wad`.

## Layout

- `prboom/`: the emulator core, as esp-box-emu has carried it (see below for its origin and changes).
- `port/`: the glue to the host firmware: `port/include/doom.hpp` is the API the
  firmware calls (init / run a frame / save / load / deinit, the video buffer for
  screenshots), `port/` implements it.

The port talks to the board through the `BoxEmu` singleton of
[esp-box-emu](https://github.com/esp-cpp/esp-box-emu) (`box-emu.hpp`: frame
buffers, `push_frame()`, `palette()`, `play_audio()`, `gamepad_state()`, ...).
[tab5-emu](https://github.com/esp-cpp/tab5-emu) provides the same API
(`using BoxEmu = Tab5Emu`), so the same sources build for both.

## Use

Add this repository as a submodule inside an ESP-IDF component and register its
sources from that component's `CMakeLists.txt` (each firmware keeps its own
component wrapper: the requirements, compile flags and linker fragment for
its target). See esp-box-emu's `components/doom/CMakeLists.txt`.

The history up to the split is esp-box-emu's history of `components/doom`.

## License

PrBoom is under the GNU General Public License, version 2 (`prboom/COPYING`). The port is under the same license. `data/doom1.wad` is id Software's freely distributable shareware episode.
