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
  opcodes[0x02] = {
      .mnemonic = "LD (BC), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x03] = {
      .mnemonic = "INC BC", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x04] = {
      .mnemonic = "INC B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x05] = {
      .mnemonic = "DEC B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x06] = {
      .mnemonic = "LD B, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x07] = {.mnemonic = "RLCA", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x08] = {
      .mnemonic = "LD (a16), SP", .instruction_size = 3, .cycle_count = 20};
  opcodes[0x09] = {
      .mnemonic = "ADD HL, BC", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x0A] = {
      .mnemonic = "LD A, (BC)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x0B] = {
      .mnemonic = "DEC BC", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x0C] = {
      .mnemonic = "INC C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x0D] = {
      .mnemonic = "DEC C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x0E] = {
      .mnemonic = "LD C, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x0F] = {.mnemonic = "RRCA", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x10] = {
      .mnemonic = "STOP n8", .instruction_size = 2, .cycle_count = 4};
  opcodes[0x11] = {
      .mnemonic = "LD DE, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x12] = {
      .mnemonic = "LD (DE), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x13] = {
      .mnemonic = "INC DE", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x14] = {
      .mnemonic = "INC D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x15] = {
      .mnemonic = "DEC D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x16] = {
      .mnemonic = "LD D, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x17] = {.mnemonic = "RLA", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x18] = {
      .mnemonic = "JR e8", .instruction_size = 2, .cycle_count = 12};
  opcodes[0x19] = {
      .mnemonic = "ADD HL, DE", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x1A] = {
      .mnemonic = "LD A, (DE)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x1B] = {
      .mnemonic = "DEC DE", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x1C] = {
      .mnemonic = "INC E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x1D] = {
      .mnemonic = "DEC E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x1E] = {
      .mnemonic = "LD E, n8", .instruction_size = 2, .cycle_count = 8};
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
  opcodes[0x27] = {.mnemonic = "DAA", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x28] = {
      .mnemonic = "JR Z, e8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x29] = {
      .mnemonic = "ADD HL, HL", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x2A] = {
      .mnemonic = "LD A, [HL+]", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x2B] = {
      .mnemonic = "DEC HL", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x2C] = {
      .mnemonic = "INC L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x2D] = {
      .mnemonic = "DEC L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x2E] = {
      .mnemonic = "LD L, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x2F] = {.mnemonic = "CPL", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x30] = {
      .mnemonic = "JR NC, e8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x31] = {
      .mnemonic = "LD SP, n16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0x32] = {
      .mnemonic = "LD (HL-), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x33] = {
      .mnemonic = "INC SP", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x34] = {
      .mnemonic = "INC (HL)", .instruction_size = 1, .cycle_count = 12};
  opcodes[0x35] = {
      .mnemonic = "DEC (HL)", .instruction_size = 1, .cycle_count = 12};
  opcodes[0x36] = {
      .mnemonic = "LD (HL), n8", .instruction_size = 2, .cycle_count = 12};
  opcodes[0x37] = {.mnemonic = "SCF", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x38] = {
      .mnemonic = "JR C, e8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x39] = {
      .mnemonic = "ADD HL, SP", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x3A] = {
      .mnemonic = "LD A, (HL-)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x3B] = {
      .mnemonic = "DEC SP", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x3C] = {
      .mnemonic = "INC A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x3D] = {
      .mnemonic = "DEC A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x3E] = {
      .mnemonic = "LD A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0x3F] = {.mnemonic = "CCF", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x40] = {
      .mnemonic = "LD B, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x41] = {
      .mnemonic = "LD B, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x42] = {
      .mnemonic = "LD B, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x43] = {
      .mnemonic = "LD B, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x44] = {
      .mnemonic = "LD B, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x45] = {
      .mnemonic = "LD B, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x46] = {
      .mnemonic = "LD B, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x47] = {
      .mnemonic = "LD B, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x48] = {
      .mnemonic = "LD C, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x49] = {
      .mnemonic = "LD C, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x4A] = {
      .mnemonic = "LD C, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x4B] = {
      .mnemonic = "LD C, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x4C] = {
      .mnemonic = "LD C, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x4D] = {
      .mnemonic = "LD C, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x4E] = {
      .mnemonic = "LD C, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x4F] = {
      .mnemonic = "LD C, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x50] = {
      .mnemonic = "LD D, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x51] = {
      .mnemonic = "LD D, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x52] = {
      .mnemonic = "LD D, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x53] = {
      .mnemonic = "LD D, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x54] = {
      .mnemonic = "LD D, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x55] = {
      .mnemonic = "LD D, L", .instruction_size = 1, .cycle_count = 4};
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
  opcodes[0x5E] = {
      .mnemonic = "LD E, (HL)", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x5F] = {
      .mnemonic = "LD E, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x60] = {
      .mnemonic = "LD H, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x61] = {
      .mnemonic = "LD H, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x62] = {
      .mnemonic = "LD H, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x63] = {
      .mnemonic = "LD H, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x64] = {
      .mnemonic = "LD H, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x65] = {
      .mnemonic = "LD H, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x66] = {
      .mnemonic = "LD H, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x67] = {
      .mnemonic = "LD H, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x68] = {
      .mnemonic = "LD L, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x69] = {
      .mnemonic = "LD L, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6A] = {
      .mnemonic = "LD L, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6B] = {
      .mnemonic = "LD L, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6C] = {
      .mnemonic = "LD L, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6D] = {
      .mnemonic = "LD L, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x6E] = {
      .mnemonic = "LD L, (HL)", .instruction_size = 1, .cycle_count = 8};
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
  opcodes[0x76] = {.mnemonic = "HALT", .instruction_size = 1, .cycle_count = 4};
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
  opcodes[0x7F] = {
      .mnemonic = "LD A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x80] = {
      .mnemonic = "ADD A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x81] = {
      .mnemonic = "ADD A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x82] = {
      .mnemonic = "ADD A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x83] = {
      .mnemonic = "ADD A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x84] = {
      .mnemonic = "ADD A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x85] = {
      .mnemonic = "ADD A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x86] = {
      .mnemonic = "ADD A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x87] = {
      .mnemonic = "ADD A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x88] = {
      .mnemonic = "ADC A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x89] = {
      .mnemonic = "ADC A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x8A] = {
      .mnemonic = "ADC A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x8B] = {
      .mnemonic = "ADC A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x8C] = {
      .mnemonic = "ADC A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x8D] = {
      .mnemonic = "ADC A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x8E] = {
      .mnemonic = "ADC A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x8F] = {
      .mnemonic = "ADC A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x90] = {
      .mnemonic = "SUB A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x91] = {
      .mnemonic = "SUB A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x92] = {
      .mnemonic = "SUB A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x93] = {
      .mnemonic = "SUB A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x94] = {
      .mnemonic = "SUB A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x95] = {
      .mnemonic = "SUB A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x96] = {
      .mnemonic = "SUB A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x97] = {
      .mnemonic = "SUB A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x98] = {
      .mnemonic = "SBC A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x99] = {
      .mnemonic = "SBC A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x9A] = {
      .mnemonic = "SBC A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x9B] = {
      .mnemonic = "SBC A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x9C] = {
      .mnemonic = "SBC A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x9D] = {
      .mnemonic = "SBC A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0x9E] = {
      .mnemonic = "SBC A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0x9F] = {
      .mnemonic = "SBC A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA0] = {
      .mnemonic = "AND A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA1] = {
      .mnemonic = "AND A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA2] = {
      .mnemonic = "AND A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA3] = {
      .mnemonic = "AND A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA4] = {
      .mnemonic = "AND A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA5] = {
      .mnemonic = "AND A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA6] = {
      .mnemonic = "AND A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xA7] = {
      .mnemonic = "AND A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA8] = {
      .mnemonic = "XOR A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xA9] = {
      .mnemonic = "XOR A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xAA] = {
      .mnemonic = "XOR A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xAB] = {
      .mnemonic = "XOR A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xAC] = {
      .mnemonic = "XOR A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xAD] = {
      .mnemonic = "XOR A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xAE] = {
      .mnemonic = "XOR A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xAF] = {
      .mnemonic = "XOR A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB0] = {
      .mnemonic = "OR A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB1] = {
      .mnemonic = "OR A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB2] = {
      .mnemonic = "OR A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB3] = {
      .mnemonic = "OR A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB4] = {
      .mnemonic = "OR A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB5] = {
      .mnemonic = "OR A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB6] = {
      .mnemonic = "OR A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xB7] = {
      .mnemonic = "OR A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB8] = {
      .mnemonic = "CP A, B", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xB9] = {
      .mnemonic = "CP A, C", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xBA] = {
      .mnemonic = "CP A, D", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xBB] = {
      .mnemonic = "CP A, E", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xBC] = {
      .mnemonic = "CP A, H", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xBD] = {
      .mnemonic = "CP A, L", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xBE] = {
      .mnemonic = "CP A, (HL)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xBF] = {
      .mnemonic = "CP A, A", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xC0] = {
      .mnemonic = "RET NZ", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xC1] = {
      .mnemonic = "POP BC", .instruction_size = 1, .cycle_count = 12};
  opcodes[0xC2] = {
      .mnemonic = "JP NZ, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xC3] = {
      .mnemonic = "JP a16", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xC4] = {
      .mnemonic = "CALL NZ, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xC5] = {
      .mnemonic = "PUSH BC", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xC6] = {
      .mnemonic = "ADD A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xC7] = {
      .mnemonic = "RST 0x00", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xC8] = {
      .mnemonic = "RET Z", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xC9] = {.mnemonic = "RET", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xCA] = {
      .mnemonic = "JP Z, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xCB] = {
      .mnemonic = "PREFIX", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xCC] = {
      .mnemonic = "CALL Z, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xCD] = {
      .mnemonic = "CALL a16", .instruction_size = 3, .cycle_count = 24};
  opcodes[0xCE] = {
      .mnemonic = "ADC A, d8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xCF] = {
      .mnemonic = "RST 0x08", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xD0] = {
      .mnemonic = "RET NC", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xD1] = {
      .mnemonic = "POP DE", .instruction_size = 1, .cycle_count = 12};
  opcodes[0xD2] = {
      .mnemonic = "JP NC, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xD4] = {
      .mnemonic = "CALL NC, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xD5] = {
      .mnemonic = "PUSH DE", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xD6] = {
      .mnemonic = "SUB A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xD7] = {
      .mnemonic = "RST 0x10", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xD8] = {
      .mnemonic = "RET C", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xD9] = {
      .mnemonic = "RETI", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xDA] = {
      .mnemonic = "JP C, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xDC] = {
      .mnemonic = "CALL C, a16", .instruction_size = 3, .cycle_count = 12};
  opcodes[0xDE] = {
      .mnemonic = "SBC A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xDF] = {
      .mnemonic = "RST 0x18", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xE0] = {
      .mnemonic = "LDH (a8), A", .instruction_size = 2, .cycle_count = 12};
  opcodes[0xE1] = {
      .mnemonic = "POP HL", .instruction_size = 1, .cycle_count = 12};
  opcodes[0xE2] = {
      .mnemonic = "LDH (C), A", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xE5] = {
      .mnemonic = "PUSH HL", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xE6] = {
      .mnemonic = "AND d8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xE7] = {
      .mnemonic = "RST 0x20", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xE8] = {
      .mnemonic = "ADD SP, e8", .instruction_size = 2, .cycle_count = 16};
  opcodes[0xE9] = {
      .mnemonic = "JP HL", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xEA] = {
      .mnemonic = "LD (a16), A", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xEE] = {
      .mnemonic = "XOR A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xEF] = {
      .mnemonic = "RST 0x28", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xF0] = {
      .mnemonic = "LDH A, (a8)", .instruction_size = 2, .cycle_count = 12};
  opcodes[0xF1] = {
      .mnemonic = "POP AF", .instruction_size = 1, .cycle_count = 12};
  opcodes[0xF2] = {
      .mnemonic = "LDH, A, (C)", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xF3] = {.mnemonic = "DI", .instruction_size = 1, .cycle_count = 4};
  opcodes[0xF5] = {
      .mnemonic = "PUSH AF", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xF6] = {
      .mnemonic = "OR A, n8", .instruction_size = 2, .cycle_count = 8};
  opcodes[0xF7] = {
      .mnemonic = "RST 0x30", .instruction_size = 1, .cycle_count = 16};
  opcodes[0xF8] = {
      .mnemonic = "LD HL, SP + e8", .instruction_size = 2, .cycle_count = 12};
  opcodes[0xF9] = {
      .mnemonic = "LD SP, HL", .instruction_size = 1, .cycle_count = 8};
  opcodes[0xFA] = {
      .mnemonic = "LD A, (a16)", .instruction_size = 3, .cycle_count = 16};
  opcodes[0xFB] = {.mnemonic = "EI", .instruction_size = 1, .cycle_count = 4};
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
  cb_opcodes[0x00] = {
      .mnemonic = "RLC B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x01] = {
      .mnemonic = "RLC C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x02] = {
      .mnemonic = "RLC D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x03] = {
      .mnemonic = "RLC E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x04] = {
      .mnemonic = "RLC H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x05] = {
      .mnemonic = "RLC L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x06] = {
      .mnemonic = "RLC (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x07] = {
      .mnemonic = "RLC A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x08] = {
      .mnemonic = "RRC B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x09] = {
      .mnemonic = "RRC C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x0A] = {
      .mnemonic = "RRC D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x0B] = {
      .mnemonic = "RRC E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x0C] = {
      .mnemonic = "RRC H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x0D] = {
      .mnemonic = "RRC L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x0E] = {
      .mnemonic = "RRC (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x0F] = {
      .mnemonic = "RRC A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x10] = {
      .mnemonic = "RL B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x11] = {
      .mnemonic = "RL C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x12] = {
      .mnemonic = "RL D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x13] = {
      .mnemonic = "RL E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x14] = {
      .mnemonic = "RL H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x15] = {
      .mnemonic = "RL L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x16] = {
      .mnemonic = "RL (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x17] = {
      .mnemonic = "RL A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x18] = {
      .mnemonic = "RR B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x19] = {
      .mnemonic = "RR C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x1A] = {
      .mnemonic = "RR D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x1B] = {
      .mnemonic = "RR E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x1C] = {
      .mnemonic = "RR H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x1D] = {
      .mnemonic = "RR L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x1E] = {
      .mnemonic = "RR (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x1F] = {
      .mnemonic = "RR A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x20] = {
      .mnemonic = "SLA B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x21] = {
      .mnemonic = "SLA C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x22] = {
      .mnemonic = "SLA D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x23] = {
      .mnemonic = "SLA E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x24] = {
      .mnemonic = "SLA H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x25] = {
      .mnemonic = "SLA L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x26] = {
      .mnemonic = "SLA (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x27] = {
      .mnemonic = "SLA A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x28] = {
      .mnemonic = "SRA B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x29] = {
      .mnemonic = "SRA C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x2A] = {
      .mnemonic = "SRA D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x2B] = {
      .mnemonic = "SRA E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x2C] = {
      .mnemonic = "SRA H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x2D] = {
      .mnemonic = "SRA L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x2E] = {
      .mnemonic = "SRA (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x2F] = {
      .mnemonic = "SRA A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x30] = {
      .mnemonic = "SWAP B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x31] = {
      .mnemonic = "SWAP C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x32] = {
      .mnemonic = "SWAP D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x33] = {
      .mnemonic = "SWAP E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x34] = {
      .mnemonic = "SWAP H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x35] = {
      .mnemonic = "SWAP L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x36] = {
      .mnemonic = "SWAP (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x37] = {
      .mnemonic = "SWAP A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x38] = {
      .mnemonic = "SRL B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x39] = {
      .mnemonic = "SRL C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x3A] = {
      .mnemonic = "SRL D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x3B] = {
      .mnemonic = "SRL E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x3C] = {
      .mnemonic = "SRL H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x3D] = {
      .mnemonic = "SRL L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x3E] = {
      .mnemonic = "SRL (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x3F] = {
      .mnemonic = "SRL A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x40] = {
      .mnemonic = "BIT 0, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x41] = {
      .mnemonic = "BIT 0, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x42] = {
      .mnemonic = "BIT 0, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x43] = {
      .mnemonic = "BIT 0, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x44] = {
      .mnemonic = "BIT 0, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x45] = {
      .mnemonic = "BIT 0, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x46] = {
      .mnemonic = "BIT 0, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x47] = {
      .mnemonic = "BIT 0, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x48] = {
      .mnemonic = "BIT 1, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x49] = {
      .mnemonic = "BIT 1, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x4A] = {
      .mnemonic = "BIT 1, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x4B] = {
      .mnemonic = "BIT 1, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x4C] = {
      .mnemonic = "BIT 1, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x4D] = {
      .mnemonic = "BIT 1, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x4E] = {
      .mnemonic = "BIT 1, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x4F] = {
      .mnemonic = "BIT 1, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x50] = {
      .mnemonic = "BIT 2, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x51] = {
      .mnemonic = "BIT 2, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x52] = {
      .mnemonic = "BIT 2, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x53] = {
      .mnemonic = "BIT 2, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x54] = {
      .mnemonic = "BIT 2, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x55] = {
      .mnemonic = "BIT 2, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x56] = {
      .mnemonic = "BIT 2, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x57] = {
      .mnemonic = "BIT 2, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x58] = {
      .mnemonic = "BIT 3, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x59] = {
      .mnemonic = "BIT 3, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x5A] = {
      .mnemonic = "BIT 3, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x5B] = {
      .mnemonic = "BIT 3, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x5C] = {
      .mnemonic = "BIT 3, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x5D] = {
      .mnemonic = "BIT 3, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x5E] = {
      .mnemonic = "BIT 3, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x5F] = {
      .mnemonic = "BIT 3, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x60] = {
      .mnemonic = "BIT 4, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x61] = {
      .mnemonic = "BIT 4, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x62] = {
      .mnemonic = "BIT 4, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x63] = {
      .mnemonic = "BIT 4, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x64] = {
      .mnemonic = "BIT 4, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x65] = {
      .mnemonic = "BIT 4, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x66] = {
      .mnemonic = "BIT 4, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x67] = {
      .mnemonic = "BIT 4, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x68] = {
      .mnemonic = "BIT 5, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x69] = {
      .mnemonic = "BIT 5, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x6A] = {
      .mnemonic = "BIT 5, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x6B] = {
      .mnemonic = "BIT 5, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x6C] = {
      .mnemonic = "BIT 5, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x6D] = {
      .mnemonic = "BIT 5, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x6E] = {
      .mnemonic = "BIT 5, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x6F] = {
      .mnemonic = "BIT 5, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x70] = {
      .mnemonic = "BIT 6, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x71] = {
      .mnemonic = "BIT 6, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x72] = {
      .mnemonic = "BIT 6, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x73] = {
      .mnemonic = "BIT 6, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x74] = {
      .mnemonic = "BIT 6, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x75] = {
      .mnemonic = "BIT 6, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x76] = {
      .mnemonic = "BIT 6, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x77] = {
      .mnemonic = "BIT 6, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x78] = {
      .mnemonic = "BIT 7, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x79] = {
      .mnemonic = "BIT 7, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x7A] = {
      .mnemonic = "BIT 7, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x7B] = {
      .mnemonic = "BIT 7, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x7C] = {
      .mnemonic = "BIT 7, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x7D] = {
      .mnemonic = "BIT 7, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x7E] = {
      .mnemonic = "BIT 7, (HL)", .instruction_size = 2, .cycle_count = 12};
  cb_opcodes[0x7F] = {
      .mnemonic = "BIT 7, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x80] = {
      .mnemonic = "RES 0, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x81] = {
      .mnemonic = "RES 0, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x82] = {
      .mnemonic = "RES 0, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x83] = {
      .mnemonic = "RES 0, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x84] = {
      .mnemonic = "RES 0, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x85] = {
      .mnemonic = "RES 0, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x86] = {
      .mnemonic = "RES 0, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x87] = {
      .mnemonic = "RES 0, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x88] = {
      .mnemonic = "RES 1, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x89] = {
      .mnemonic = "RES 1, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x8A] = {
      .mnemonic = "RES 1, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x8B] = {
      .mnemonic = "RES 1, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x8C] = {
      .mnemonic = "RES 1, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x8D] = {
      .mnemonic = "RES 1, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x8E] = {
      .mnemonic = "RES 1, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x8F] = {
      .mnemonic = "RES 1, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x90] = {
      .mnemonic = "RES 2, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x91] = {
      .mnemonic = "RES 2, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x92] = {
      .mnemonic = "RES 2, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x93] = {
      .mnemonic = "RES 2, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x94] = {
      .mnemonic = "RES 2, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x95] = {
      .mnemonic = "RES 2, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x96] = {
      .mnemonic = "RES 2, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x97] = {
      .mnemonic = "RES 2, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x98] = {
      .mnemonic = "RES 3, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x99] = {
      .mnemonic = "RES 3, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x9A] = {
      .mnemonic = "RES 3, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x9B] = {
      .mnemonic = "RES 3, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x9C] = {
      .mnemonic = "RES 3, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x9D] = {
      .mnemonic = "RES 3, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0x9E] = {
      .mnemonic = "RES 3, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0x9F] = {
      .mnemonic = "RES 3, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA0] = {
      .mnemonic = "RES 4, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA1] = {
      .mnemonic = "RES 4, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA2] = {
      .mnemonic = "RES 4, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA3] = {
      .mnemonic = "RES 4, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA4] = {
      .mnemonic = "RES 4, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA5] = {
      .mnemonic = "RES 4, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA6] = {
      .mnemonic = "RES 4, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xA7] = {
      .mnemonic = "RES 4, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA8] = {
      .mnemonic = "RES 5, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xA9] = {
      .mnemonic = "RES 5, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xAA] = {
      .mnemonic = "RES 5, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xAB] = {
      .mnemonic = "RES 5, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xAC] = {
      .mnemonic = "RES 5, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xAD] = {
      .mnemonic = "RES 5, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xAE] = {
      .mnemonic = "RES 5, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xAF] = {
      .mnemonic = "RES 5, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB0] = {
      .mnemonic = "RES 6, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB1] = {
      .mnemonic = "RES 6, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB2] = {
      .mnemonic = "RES 6, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB3] = {
      .mnemonic = "RES 6, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB4] = {
      .mnemonic = "RES 6, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB5] = {
      .mnemonic = "RES 6, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB6] = {
      .mnemonic = "RES 6, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xB7] = {
      .mnemonic = "RES 6, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB8] = {
      .mnemonic = "RES 7, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xB9] = {
      .mnemonic = "RES 7, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xBA] = {
      .mnemonic = "RES 7, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xBB] = {
      .mnemonic = "RES 7, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xBC] = {
      .mnemonic = "RES 7, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xBD] = {
      .mnemonic = "RES 7, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xBE] = {
      .mnemonic = "RES 7, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xBF] = {
      .mnemonic = "RES 7, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC0] = {
      .mnemonic = "SET 0, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC1] = {
      .mnemonic = "SET 0, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC2] = {
      .mnemonic = "SET 0, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC3] = {
      .mnemonic = "SET 0, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC4] = {
      .mnemonic = "SET 0, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC5] = {
      .mnemonic = "SET 0, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC6] = {
      .mnemonic = "SET 0, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xC7] = {
      .mnemonic = "SET 0, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC8] = {
      .mnemonic = "SET 1, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xC9] = {
      .mnemonic = "SET 1, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xCA] = {
      .mnemonic = "SET 1, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xCB] = {
      .mnemonic = "SET 1, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xCC] = {
      .mnemonic = "SET 1, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xCD] = {
      .mnemonic = "SET 1, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xCE] = {
      .mnemonic = "SET 1, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xCF] = {
      .mnemonic = "SET 1, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD0] = {
      .mnemonic = "SET 2, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD1] = {
      .mnemonic = "SET 2, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD2] = {
      .mnemonic = "SET 2, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD3] = {
      .mnemonic = "SET 2, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD4] = {
      .mnemonic = "SET 2, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD5] = {
      .mnemonic = "SET 2, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD6] = {
      .mnemonic = "SET 2, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xD7] = {
      .mnemonic = "SET 2, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD8] = {
      .mnemonic = "SET 3, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xD9] = {
      .mnemonic = "SET 3, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xDA] = {
      .mnemonic = "SET 3, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xDB] = {
      .mnemonic = "SET 3, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xDC] = {
      .mnemonic = "SET 3, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xDD] = {
      .mnemonic = "SET 3, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xDE] = {
      .mnemonic = "SET 3, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xDF] = {
      .mnemonic = "SET 3, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE0] = {
      .mnemonic = "SET 4, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE1] = {
      .mnemonic = "SET 4, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE2] = {
      .mnemonic = "SET 4, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE3] = {
      .mnemonic = "SET 4, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE4] = {
      .mnemonic = "SET 4, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE5] = {
      .mnemonic = "SET 4, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE6] = {
      .mnemonic = "SET 4, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xE7] = {
      .mnemonic = "SET 4, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE8] = {
      .mnemonic = "SET 5, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xE9] = {
      .mnemonic = "SET 5, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xEA] = {
      .mnemonic = "SET 5, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xEB] = {
      .mnemonic = "SET 5, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xEC] = {
      .mnemonic = "SET 5, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xED] = {
      .mnemonic = "SET 5, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xEE] = {
      .mnemonic = "SET 5, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xEF] = {
      .mnemonic = "SET 5, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF0] = {
      .mnemonic = "SET 6, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF1] = {
      .mnemonic = "SET 6, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF2] = {
      .mnemonic = "SET 6, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF3] = {
      .mnemonic = "SET 6, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF4] = {
      .mnemonic = "SET 6, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF5] = {
      .mnemonic = "SET 6, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF6] = {
      .mnemonic = "SET 6, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xF7] = {
      .mnemonic = "SET 6, A", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF8] = {
      .mnemonic = "SET 7, B", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xF9] = {
      .mnemonic = "SET 7, C", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xFA] = {
      .mnemonic = "SET 7, D", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xFB] = {
      .mnemonic = "SET 7, E", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xFC] = {
      .mnemonic = "SET 7, H", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xFD] = {
      .mnemonic = "SET 7, L", .instruction_size = 2, .cycle_count = 8};
  cb_opcodes[0xFE] = {
      .mnemonic = "SET 7, (HL)", .instruction_size = 2, .cycle_count = 16};
  cb_opcodes[0xFF] = {
      .mnemonic = "SET 7, A", .instruction_size = 2, .cycle_count = 8};

  // End fill
  return cb_opcodes;
}();

}  // namespace gbdmg::instructions

#endif
