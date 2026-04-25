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
  opcodes[0x1F] = {.mnemonic = "RRA", .instruction_size = 1, .cycle_count = 4};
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
  opcodes[0x25] = {
      .mnemonic = "DEC H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x26] = {
      .mnemonic = "LD H, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x28] = {
      .mnemonic = "JR Z, e8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x2A] = {
      .mnemonic = "LD A, [HL+]", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x2C] = {
      .mnemonic = "INC L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x2D] = {
      .mnemonic = "DEC L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x30] = {
      .mnemonic = "JR NC, e8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x31] = {
      .mnemonic = "LD SP, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x32] = {
      .mnemonic = "LD (HL-), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x3D] = {
      .mnemonic = "DEC A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x3E] = {
      .mnemonic = "LD A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x46] = {
      .mnemonic = "LD B, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x47] = {
      .mnemonic = "LD B, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x4E] = {
      .mnemonic = "LD C, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x4F] = {
      .mnemonic = "LD C, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x56] = {
      .mnemonic = "LD D, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x57] = {
      .mnemonic = "LD D, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x58] = {
      .mnemonic = "LD E, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x59] = {
      .mnemonic = "LD E, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x5A] = {
      .mnemonic = "LD E, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x5B] = {
      .mnemonic = "LD E, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x5C] = {
      .mnemonic = "LD E, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x5D] = {
      .mnemonic = "LD E, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x5F] = {
      .mnemonic = "LD E, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x5F] = {
      .mnemonic = "LD E, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x60] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x61] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x62] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x63] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x64] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x65] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x67] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x68] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x69] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6A] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6B] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6C] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6D] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6F] = {
      .mnemonic = "LD L, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x70] = {
      .mnemonic = "LD (HL), B", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x71] = {
      .mnemonic = "LD (HL), C", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x72] = {
      .mnemonic = "LD (HL), D", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x73] = {
      .mnemonic = "LD (HL), E", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x74] = {
      .mnemonic = "LD (HL), H", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x75] = {
      .mnemonic = "LD (HL), L", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x77] = {
      .mnemonic = "LD (HL), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x78] = {
      .mnemonic = "LD A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x79] = {
      .mnemonic = "LD A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x7A] = {
      .mnemonic = "LD A, D", .instruction_size = 1, .cycle_count = 4};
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
  opcodes[0xAE] = {
      .mnemonic = "XOR A, (HL)", .instruction_size = 1, .cycle_count = 8};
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
  opcodes[0xC8] = {
      .mnemonic = "RET Z", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xC9] = {.mnemonic = "RET", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xCB] = {
      .mnemonic = "PREFIX", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xCD] = {
      .mnemonic = "CALL a16", .instruction_size = 3, .cycle_count = 24};
  opcodes[0xCE] = {
      .mnemonic = "ADC A, d8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xD0] = {
      .mnemonic = "RET NC", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xD1] = {
      .mnemonic = "POP DE", .instruction_size = 1, .cycle_count = 12};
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
  opcodes[0xEE] = {
      .mnemonic = "XOR A, n8", .instruction_size = 2, .cycle_count = 8};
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

constexpr auto cb_opcode_table = []() {
  std::array<OpcodeInfo, 256> cb_opcodes{};
  // Fill
  cb_opcodes[0x19] = {
      .mnemonic = "RR C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x1A] = {
      .mnemonic = "RR D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x1F] = {
      .mnemonic = "RR A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x38] = {
      .mnemonic = "SRL B", .instruction_size = 2, .cycle_count = 8};
  // End fill
  return cb_opcodes;
}();

}  // namespace gbdmg::instructions

#endif
