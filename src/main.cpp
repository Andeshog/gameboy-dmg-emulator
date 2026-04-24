/*
Example main loop
while running:
    while !ppu.frame_ready:
        cpu_step() 1 M-cycle
        ppu_step(4) 4 T-cycle = 1 M-cycle
        timer_step(4)
        apu_step(4)

    render_frame(ppu.framebuffer)
    sleep_until_next_frame()   // vsync or manual timing
    ppu.frame_ready = false
*/

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_video.h>
#include <spdlog/spdlog.h>

#include <cassert>
#include <chrono>
#include <cstdint>
#include <vector>

#include "definitions.hpp"
#include "sdl.hpp"
#include "utils.hpp"

int main() {
  auto rom = gbdmg::utils::load_rom_from_file(DEFAULT_ROM_PATH);
  if (!rom) {
    SPDLOG_ERROR("Failed to open ROM: {}", rom.error());
    return 1;
  }
  auto rom_vec = rom.value();
  auto range = gbdmg::utils::DataRange{
      .start = gbdmg::definitions::cartridge_header_start,
      .end = gbdmg::definitions::cartridge_header_end};
  // gbdmg::utils::dump_hex(rom_vec, range);
  gbdmg::utils::disassemble(rom_vec, range);
  auto nintendo_logo = gbdmg::utils::get_nintendo_logo(rom_vec);
  gbdmg::utils::dump_hex(nintendo_logo);
  std::vector<uint8_t> framebuffer(gbdmg::definitions::display_size, 0);

  // Center the logo
  constexpr int logo_x = (gbdmg::definitions::display_width - 48) / 2;  // 56
  constexpr int logo_y = (gbdmg::definitions::display_height - 8) / 2;  // 68

  auto logo = gbdmg::utils::render_nintendo_logo(nintendo_logo);

  for (int row = 0; row < 8; ++row) {
    for (int col = 0; col < 48; ++col) {
      framebuffer[(logo_y + row) * gbdmg::definitions::display_width + logo_x +
                  col] = logo[row * 48 + col];
    }
  }

  auto host_result = sdl::init_host();
  if (!host_result) {
    SPDLOG_ERROR("SDL init failed: {}", host_result.error());
    return 1;
  }
  auto host = host_result.value();
  // sdl::render(framebuffer, host);

  // std::vector<uint8_t> framebuffer(gbdmg::definitions::display_size, 0);
  bool quit = false;
  while (!quit) {
    const auto frame_start = std::chrono::steady_clock::now();
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT) {
        quit = true;
      }
    }
    sdl::render(framebuffer, host);
  }
  return 0;
}
