#ifndef GB_DMB_DEFINITIONS_HPP
#define GB_DMB_DEFINITIONS_HPP

#include <array>
#include <cstdint>
#include <vector>

/*
CLANG-FORMAT-OFF
Control unit decodes executed instructions and generates control signals. Checks
and dispatches interrupts.

Register file:
- 16 bit Program Counter (PC)
- 16 bit Stack Pointer (SP)
- 8 bit Accumulator (A)
- 8 bit Flags register (F)
- General-purpose register pairs with two 8-bit halves
    - BC, DE, HL
- 8 bit Instruction Register (IR)
- 8 bit Interrupt Enable (IE)

8 bit Arithmetic Logic Unit (ALU) with two 8-bit input ports.
Outputs to either register file or CPU data bus.

16 bit Increment/Decrement Unit (IDU).
Performs increment/decrement operations on the 16 bit address bus value.
Independent of ALU. Outputs back to register file either to a register pair or
16 bit register.

-----------------------------------------------------------------------------

- CPU perform 1 mem access per M-cycle, cannot use that data during same M-cycle
    -> Every instruction needs one machine cycle for fetch, and at least one for
       decode/execute. Fetch always overlap with the last machine cycle of
       previous instruction

CLANG-FORMAT-ON
*/

namespace gbdmg::definitions {
constexpr auto system_clock_frequency = 4194304;  // Hz
constexpr auto vram_size = 8192;
constexpr auto ram_size = 8192;
constexpr auto max_rom_size = 0x7FFF + 1;
constexpr auto cartridge_header_start = 0x0100;
constexpr auto cartridge_header_end = 0x014F;
constexpr auto nintendo_logo_start = 0x0104;
constexpr auto nintendo_logo_end = 0x0133;
constexpr auto nintendo_logo_size = nintendo_logo_end - nintendo_logo_start + 1;
constexpr auto nintendo_logo_height = 8;
constexpr auto nintendo_logo_width = 48;
constexpr auto title_start = 0x0134;
constexpr auto title_end = 0x0143;
constexpr auto display_width = 160;
constexpr auto display_height = 144;
constexpr auto display_size = display_width * display_height;
constexpr auto cartridge_type_addr = 0x0147;
constexpr auto program_start_addr = 0x0100;
constexpr auto io_start = 0xFF00;
constexpr auto io_end = 0xFF7F;
constexpr auto num_io_registers = io_end - io_start + 1;
constexpr auto high_ram_start = 0xFF80;
constexpr auto high_ram_end = 0xFFFE;
constexpr auto high_ram_size = high_ram_end - high_ram_start + 1;
constexpr auto rom_bank_end = 0x7FFF;
constexpr auto video_ram_start = 0x8000;
constexpr auto video_ram_end = 0x9FFF;
constexpr auto work_ram_start = 0xC000;
constexpr auto work_ram_end = 0xDFFF;
constexpr auto echo_ram_start = 0xE000;
constexpr auto echo_ram_end = 0xFDFF;
constexpr auto oam_start = 0xFE00;
constexpr auto oam_end = 0xFE9F;
constexpr auto oam_size = oam_end - oam_start + 1;
constexpr auto interrupt_enable_register = 0xFFFF;
constexpr auto serial_transfer_start = 0xFF01;
constexpr auto serial_transfer_end = 0xFF02;
constexpr auto num_interrupts = 5;
constexpr auto interrupt_start = 0x0040;
constexpr auto diff_between_interrupts = 0x08;

constexpr auto io_vblank_interrupt_addr = 0x0F;
constexpr auto io_lcdc = 0x40;
constexpr auto io_stat = 0x41;
constexpr auto io_lyc_addr = 0x45;

constexpr auto div_register = 0x04;
constexpr auto tima_register = 0x05;
constexpr auto tma_register = 0x06;
constexpr auto tac_register = 0x07;
constexpr auto timer_interrupt_flag = 0x0F;
constexpr auto div_counter_size = 256;
// flags are the top bits of register F
constexpr auto z_flag = 0b1000'0000;
constexpr auto n_flag = 0b0100'0000;
constexpr auto h_flag = 0b0010'0000;
constexpr auto c_flag = 0b0001'0000;

constexpr auto tile_height = 8;
constexpr auto tile_width = 8;
constexpr auto tile_depth = 2;
constexpr auto tile_size =
    tile_width * tile_height * tile_depth;  // width * height * depth
constexpr auto num_tiles_in_vram = 384;
constexpr auto bg_width = 256;
constexpr auto bg_height = 256;
constexpr auto lcdc_address = 0xFF40;
constexpr auto scy_address = 0xFF42;
constexpr auto scx_address = 0xFF43;
constexpr auto bgp_address = 0xFF47;
constexpr auto wy_address = 0xFF4A;
constexpr auto wx_address = 0xFF4B;
constexpr auto tile_map0_start = 0x9800;
constexpr auto tile_map1_start = 0x9C00;
constexpr auto tile_block0_start = 0x8000;
constexpr auto two_bytes_size = 16;
constexpr auto tile_map_width = 32;
constexpr auto tile_map_height = 32;

namespace lcd_control {
constexpr auto lcd_and_ppu_enable_flag = 0b1000'0000;
constexpr auto window_tile_map_flag = 0b0100'0000;
constexpr auto window_enable_flag = 0b0010'0000;
constexpr auto bg_and_window_tiles_flag = 0b0001'0000;
constexpr auto bg_tile_map_area_flag = 0b0000'1000;
constexpr auto obj_size_flag = 0b0000'0100;
constexpr auto obj_enable_flag = 0b0000'0010;
constexpr auto bg_and_window_enable_flag = 0b0000'0001;
}  // namespace lcd_control

constexpr auto ly_scanline_register = 0xFF44;
constexpr auto ly_compare_register = 0xFF45;
constexpr auto stat_register = 0xFF41;

constexpr auto num_scanlines_per_frame = 154;
constexpr auto num_dots_per_scanline = 456;
constexpr auto dot_per_machine_cycle = 1;
constexpr auto mode2_num_dots = 80;
constexpr auto mode3_num_dots_min = 172;
constexpr auto mode3_num_dots_max = 289;
constexpr auto mode0_num_dots_min = 87;
constexpr auto mode0_num_dots_max = 204;
constexpr auto mode1_num_scanlines = 10;

constexpr auto last_bit_mask = 0b1000'0000;
constexpr auto first_bit_mask = 0b0000'0001;

struct Registers {
  uint8_t a{0x01};
  uint8_t b{0x00};
  uint8_t c{0x13};
  uint8_t d{0x00};
  uint8_t e{0xD8};
  uint8_t f{0xB0};
  uint8_t h{0x01};
  uint8_t l{0x4D};
};

struct GameBoyState {
  uint16_t program_counter{program_start_addr};
  uint16_t stack_pointer{0xFFFE};
  Registers registers{};
  std::vector<uint8_t> rom{};
  std::array<uint8_t, vram_size> vram{};
  std::array<uint8_t, ram_size> ram{};
  std::array<uint8_t, high_ram_size> hram{};
  std::array<uint8_t, num_io_registers> io{};
  std::array<uint8_t, oam_size> oam{};
  bool ime{false};  // master interrupt enable
  bool ime_pending{false};
  uint8_t ie{};  // interrupt enable register
  bool halted{false};
  uint64_t cycles{};
  uint8_t ly{};
  uint16_t ppu_cycles{};
  uint16_t div_counter{};
  uint16_t timer_counter{};
  uint16_t window_line_counter{};
};
}  // namespace gbdmg::definitions

#endif  // GB_DMB_DEFINITIONS_HPP
