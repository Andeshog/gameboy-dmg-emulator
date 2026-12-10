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
#include <spdlog/cfg/env.h>
#include <spdlog/spdlog.h>

#include <cassert>
#include <cstdint>
#include <filesystem>
#include <vector>

#include "cpu.hpp"
#include "definitions.hpp"
#include "ppu.hpp"
#include "sdl.hpp"
#include "utils.hpp"

int main(int argc, char** argv) {
  spdlog::cfg::load_env_levels();
  auto rom_path = [&]() -> std::filesystem::path {
    if (argc == 2) {
      return std::filesystem::path{argv[1]};
    } else {
      return std::filesystem::path{DEFAULT_ROM_PATH};
    }
  }();
  auto rom = gbdmg::utils::load_rom_from_file(rom_path);
  if (!rom) {
    SPDLOG_ERROR("Failed to open ROM: {}", rom.error());
    return 1;
  }
  auto rom_vec = rom.value();
  auto state = gbdmg::definitions::GameBoyState{};
  state.rom = rom_vec;
  // auto range = gbdmg::utils::DataRange{
  //     .start = gbdmg::definitions::program_start_addr, .end = 0x0170};
  // gbdmg::utils::dump_hex(rom_vec, range);
  // gbdmg::utils::disassemble(rom_vec, range);
  auto nintendo_logo = gbdmg::utils::get_nintendo_logo(rom_vec);
  std::array<uint8_t, gbdmg::definitions::display_size> framebuffer{};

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

  bool quit = false;
  while (!quit) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT) {
        quit = true;
      }
    }
    if (state.ime_pending) {
      state.ime = true;
      state.ime_pending = false;
    }

    auto if_reg = state.io[0x0F];
    auto pending = state.ie & if_reg & 0x1F;

    if (state.halted && pending) {
      state.halted = false;
    }

    if (state.ime && pending) {
      state.ime = false;

      // Find the highest priority interrupt
      for (auto i = 0; i < gbdmg::definitions::num_interrupts; ++i) {
        if (pending & (1 << i)) {
          state.io[0x0F] &= ~(1 << i);

          state.stack_pointer--;
          gbdmg::utils::write_memory(
              state, state.stack_pointer--,
              gbdmg::utils::extract_high(state.program_counter));
          gbdmg::utils::write_memory(
              state, state.stack_pointer,
              gbdmg::utils::extract_low(state.program_counter));

          state.program_counter =
              gbdmg::definitions::interrupt_start +
              (i * gbdmg::definitions::diff_between_interrupts);
          break;
        }
      }
    }
    if (state.halted) {
      gbdmg::step_ppu(state, 4, framebuffer);
      gbdmg::utils::step_timer(state, 4);
      state.cycles += 4;
    } else {
      auto cycle_count = gbdmg::cpu::cpu_cycle(state);

      if (!cycle_count.has_value()) {
        quit = true;
        SPDLOG_INFO("Ran {} cycles.", state.cycles);
        break;
      }
      auto cycles = cycle_count.value();
      state.cycles += cycles;
      gbdmg::step_ppu(state, cycles, framebuffer);
      gbdmg::utils::step_timer(state, cycles);
    }
    if (state.ly == (gbdmg::definitions::num_scanlines_per_frame -
                     gbdmg::definitions::mode1_num_scanlines)) {
      sdl::render(framebuffer, host);
    }
  }
  sdl::shutdown_host(host);
  return 0;
}
