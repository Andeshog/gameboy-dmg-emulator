#ifndef GB_DMG_EMULATOR_INSTRUCTIONS_HPP
#define GB_DMG_EMULATOR_INSTRUCTIONS_HPP

#include <array>
#include <cstdint>
#include <string>

namespace gbdmg::instructions {
struct OpcodeInfo {
  std::string mnemonic{"UNKNOWN"};
  uint8_t instruction_size{1};
  uint8_t cycle_count{4};
};
constexpr auto opcode_table = []() {
  std::array<OpcodeInfo, 256> opcodes{};

  // FILL OPCODES
  opcodes[0x00] = {.mnemonic = "NOP", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x01] = {
      .mnemonic = "LD BC, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x03] = {
      .mnemonic = "INC BC", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x05] = {
      .mnemonic = "DEC B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x06] = {
      .mnemonic = "LD B, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x0D] = {
      .mnemonic = "DEC C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x0E] = {
      .mnemonic = "LD C, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x11] = {
      .mnemonic = "LD DE, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x12] = {
      .mnemonic = "LD (DE), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x13] = {
      .mnemonic = "INC DE", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x14] = {
      .mnemonic = "INC D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x18] = {
      .mnemonic = "JR e8", .instruction_size = 2, .cycle_count = 12};
  opcodes[0x1A] = {
      .mnemonic = "LD A, (DE)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x1C] = {
      .mnemonic = "INC E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x20] = {
      .mnemonic = "JR NZ, r8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x21] = {
      .mnemonic = "LD HL, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x22] = {
      .mnemonic = "LD (HL+), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x23] = {
      .mnemonic = "INC HL", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x24] = {
      .mnemonic = "INC H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x28] = {
      .mnemonic = "JR Z, e8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x2A] = {
      .mnemonic = "LD A, [HL+]", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x2C] = {
      .mnemonic = "INC L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x2D] = {
      .mnemonic = "DEC L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x31] = {
      .mnemonic = "LD SP, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x32] = {
      .mnemonic = "LD (HL-), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x3E] = {
      .mnemonic = "LD A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x46] = {
      .mnemonic = "LD B, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x47] = {
      .mnemonic = "LD B, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x77] = {
      .mnemonic = "LD (HL), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x78] = {
      .mnemonic = "LD A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x7B] = {
      .mnemonic = "LD A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x7C] = {
      .mnemonic = "LD A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x7D] = {
      .mnemonic = "LD A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x7E] = {
      .mnemonic = "LD A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xA0] = {
      .mnemonic = "AND A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA9] = {
      .mnemonic = "XOR A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB1] = {
      .mnemonic = "OR A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB7] = {
      .mnemonic = "OR A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xC1] = {
      .mnemonic = "POP BC", .instruction_size = 1, .cycle_count = 12};
  opcodes[0xC3] = {
      .mnemonic = "JP a16", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xC4] = {
      .mnemonic = "CALL NZ, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xC5] = {
      .mnemonic = "PUSH BC", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xC6] = {
      .mnemonic = "ADD A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xC9] = {.mnemonic = "RET", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xCD] = {
      .mnemonic = "CALL a16", .instruction_size = 3, .cycle_count = 24};
  opcodes[0xCE] = {
      .mnemonic = "ADC A, d8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xD5] = {
      .mnemonic = "PUSH DE", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xD6] = {
      .mnemonic = "SUB A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xE0] = {
      .mnemonic = "LDH (a8), A", .instruction_size = 2, .cycle_count = 12};
  opcodes[0xE1] = {
      .mnemonic = "POP HL", .instruction_size = 1, .cycle_count = 12};
  opcodes[0xE5] = {
      .mnemonic = "PUSH HL", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xE6] = {
      .mnemonic = "AND d8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xEA] = {
      .mnemonic = "LD (a16), A", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xF0] = {
      .mnemonic = "LDH A, (a8)", .instruction_size = 2, .cycle_count = 12};
  opcodes[0xF1] = {
      .mnemonic = "POP AF", .instruction_size = 1, .cycle_count = 12};
  opcodes[0xF3] = {.mnemonic = "DI", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xF5] = {
      .mnemonic = "PUSH AF", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xF7] = {
      .mnemonic = "RST 0x30", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xFA] = {
      .mnemonic = "LD A, (a16)", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xFE] = {
      .mnemonic = "CP A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xFF] = {
      .mnemonic = "RST 0x38", .instruction_size = 1, .cycle_count = 16};

  // END FILL

  return opcodes;
}();
}  // namespace gbdmg::instructions

#endif
