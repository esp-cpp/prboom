// Doom (PrBoom) as an emulator-SDK core: the port's own glue
// (../port/doom.cpp, on emu-sdk's compat layer) behind emu::sdk::Core. Doom
// reads its WAD itself and keeps its zone memory in the firmware's scratch
// block (LaunchInfo::scratch, SDK 1.2).
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>

#include "box-emu.hpp"
#include "doom.hpp"
#include "emu/sdk.hpp"

namespace sdk = emu::sdk;

namespace {

constexpr uint16_t kWidth = 320, kHeight = 240;

// Doom labels a save with its slot ("Save Slot N"); the firmware's save
// path ends in it (..._<slot><extension>), else 0
int slot_of(const char *path) {
  const char *dot = strrchr(path, '.');
  const char *end = dot ? dot : path + strlen(path);
  const char *p = end;
  while (p > path && isdigit(static_cast<unsigned char>(p[-1]))) {
    p--;
  }
  return p < end ? atoi(p) : 0;
}

class DoomCore final : public sdk::Core {
public:
  sdk::Status start(const sdk::LaunchInfo &game) noexcept override {
    if (!game.rom_path || !*game.rom_path) {
      return sdk::Status::Unsupported;
    }
    BoxEmu::get().launch(game); // (its scratch block: Doom's zone memory)
    init_doom(game.rom_path, nullptr, 0);
    started_ = true;
    return sdk::Status::Ok;
  }

  void run() noexcept override { run_doom_rom(); }

  void reset() noexcept override { reset_doom(); }

  bool save_state(const char *path) noexcept override {
    if (!path || !*path) {
      return false;
    }
    save_doom(path, slot_of(path));
    return true;
  }

  bool load_state(const char *path) noexcept override {
    FILE *f = path && *path ? fopen(path, "rb") : nullptr;
    if (!f) {
      return false;
    }
    fclose(f);
    load_doom(path, slot_of(path));
    return true;
  }

  sdk::Frame frame() noexcept override {
    const auto buffer = get_doom_video_buffer();
    if (buffer.empty()) {
      return {};
    }
    return {reinterpret_cast<const uint16_t *>(buffer.data()), kWidth, kHeight, kWidth};
  }

  // (its sound task waits while the pause menu is up)
  void paused(bool paused) noexcept override {
    if (paused) {
      pause_doom_tasks();
    } else {
      resume_doom_tasks();
    }
  }

  void stop() noexcept override {
    if (started_) {
      deinit_doom();
      started_ = false;
    }
  }

private:
  bool started_ = false;
};

DoomCore s_core;

const sdk::CoreInfo s_info = {
    .size = sizeof(sdk::CoreInfo),
    .sdk_version = sdk::kVersion,
    .name = "doom",
    .version = DOOM_CORE_VERSION,
    .save_extension = "_doom.sav",
    .display_width = kWidth,
    .display_height = kHeight,
    .core = &s_core,
    .settings = nullptr,
    .setting_count = 0,
};

} // namespace

EMU_SDK_CORE(s_info)
