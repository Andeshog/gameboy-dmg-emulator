#include "cpu.hpp"

#include <unistd.h>

#include <cstdint>

#include "instructions.hpp"
#include "utils.hpp"

uint8_t gbdmg::cpu::cpu_cycle(definitions::GameBoyState& state) {
  auto opcode = utils::read_memory(state, state.program_counter++);
  SPDLOG_DEBUG("Executing opcode: 0x{:02X} {}", opcode,
               instructions::opcode_table[opcode].mnemonic);

  switch (opcode) {
    case 0x00:
      break;

    case 0x0E: {
      state.registers.c = utils::read_memory(state, state.program_counter++);
      break;
    }

    case 0x11: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.registers.d = high;
      state.registers.e = low;
      break;
    }

    case 0x21: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.registers.l = low;
      state.registers.h = high;
      break;
    }
    case 0x2A: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.a = utils::read_memory(state, hl++);
      state.registers.h = utils::extract_high(hl);
      state.registers.l = utils::extract_low(hl);
      break;
    }
    case 0x47: {
      state.registers.b = state.registers.a;
      break;
    }

    case 0xC3: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.program_counter = utils::make_u16(high, low);
      break;
    }

    default:
      SPDLOG_ERROR("Unknown opcode: 0x{:02X}", opcode);
      break;
  }
  return instructions::opcode_table[opcode].cycle_count;
}
