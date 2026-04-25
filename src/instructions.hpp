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
  opcodes[0x0D] = {
      .mnemonic = "DEC C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x0E] = {
      .mnemonic = "LD C, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x11] = {
      .mnemonic = "LD DE, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x12] = {
      .mnemonic = "LD (DE), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x14] = {
      .mnemonic = "INC D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x1C] = {
      .mnemonic = "INC E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x20] = {
      .mnemonic = "JR NZ, r8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x21] = {
      .mnemonic = "LD HL, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x2A] = {
      .mnemonic = "LD A, [HL+]", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x31] = {
      .mnemonic = "LD SP, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x46] = {
      .mnemonic = "LD B, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x47] = {
      .mnemonic = "LD B, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x78] = {
      .mnemonic = "LD A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x7B] = {
      .mnemonic = "LD A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x7E] = {
      .mnemonic = "LD A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xA0] = {
      .mnemonic = "AND A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xC3] = {
      .mnemonic = "JP a16", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xC9] = {.mnemonic = "RET", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xCD] = {
      .mnemonic = "CALL a16", .instruction_size = 3, .cycle_count = 24};
  opcodes[0xCE] = {
      .mnemonic = "ADC A, d8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xE6] = {
      .mnemonic = "AND d8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xF0] = {
      .mnemonic = "LDH A, (a8)", .instruction_size = 2, .cycle_count = 12};
  opcodes[0xEA] = {
      .mnemonic = "LD (a16), A", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xF3] = {.mnemonic = "DI", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xF7] = {
      .mnemonic = "RST 0x30", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xFF] = {
      .mnemonic = "RST 0x38", .instruction_size = 1, .cycle_count = 16};

  // END FILL

  return opcodes;
}();
}  // namespace gbdmg::instructions

#endif
