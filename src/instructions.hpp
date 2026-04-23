#ifndef GB_DMG_EMULATOR_INSTRUCTIONS_HPP
#define GB_DMG_EMULATOR_INSTRUCTIONS_HPP

#include <array>
#include <cstdint>
#include <string>

namespace gbdmg::instructions {
struct OpcodeInfo {
  std::string mnemonic{"UNKNOWN"};
  uint8_t instruction_size{1};
  uint8_t cycle_count{1};
};
constexpr auto opcode_table = []() {
  std::array<OpcodeInfo, 256> opcodes{};

  // FILL OPCODES
  opcodes[0x00] = {.mnemonic = "NOP", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xC3] = {
      .mnemonic = "JP a16", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xCE] = {
      .mnemonic = "ADC A, d8", .instruction_size = 2, .cycle_count = 8};

  // END FILL

  return opcodes;
}();
}  // namespace gbdmg::instructions

#endif
