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

#include <spdlog/spdlog.h>

#include "definitions.hpp"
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
}
