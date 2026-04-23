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

#include "utils.hpp"

int main() {
  auto rom = gbdmg::utils::load_rom_from_file(DEFAULT_ROM_PATH);
  if (!rom) {
    return 1;
  }
  auto rom_vec = rom.value();
  constexpr auto max_count = 10;
  for (auto i = 0; i < rom_vec.size(); ++i) {
    auto byte = rom_vec[i];
    // SPDLOG_INFO("byte: {:02X}", byte);
    if (byte == 0xCB) {
      assert(i + 1 < rom_vec.size() && "out of bounds");
      SPDLOG_INFO("CB prefix, next byte is {:0X}", rom_vec[i + 1]);
    }
  }
}
