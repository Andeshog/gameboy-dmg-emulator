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
constexpr auto display_width = 144;
constexpr auto display_height = 160;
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
  uint8_t ie{};     // interrupt enable register
  bool halted{false};
  uint64_t cycles{};
};
}  // namespace gbdmg::definitions

#endif  // GB_DMB_DEFINITIONS_HPP
