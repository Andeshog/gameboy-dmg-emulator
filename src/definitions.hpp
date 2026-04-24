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
constexpr auto max_rom_size = 132768;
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

struct Registers {
  uint8_t a{};
  uint8_t b{};
  uint8_t c{};
  uint8_t d{};
  uint8_t e{};
  uint8_t f{};
  uint8_t h{};
  uint8_t l{};
};

struct GameBoyState {
  uint16_t program_counter{};
  uint16_t stack_pointer{};
  Registers registers{};
  std::vector<uint8_t> rom{};
  std::array<uint8_t, vram_size> vram{};
  std::array<uint8_t, ram_size> ram{};
};
}  // namespace gbdmg::definitions

#endif  // GB_DMB_DEFINITIONS_HPP
