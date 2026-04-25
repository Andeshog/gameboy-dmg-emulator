#include "cpu.hpp"

#include <unistd.h>

#include <cstdint>
#include <optional>

#include "definitions.hpp"
#include "instructions.hpp"
#include "utils.hpp"

std::optional<uint8_t> gbdmg::cpu::cpu_cycle(definitions::GameBoyState& state) {
  auto opcode = utils::read_memory(state, state.program_counter++);
  SPDLOG_DEBUG("Executing opcode: 0x{:02X} {}", opcode,
               instructions::opcode_table[opcode].mnemonic);

  switch (opcode) {
    case 0x00:
      break;

    case 0x0D: {
      auto old = state.registers.c--;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.c == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x00);
      break;
    }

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

    case 0x12: {
      auto addr = utils::make_u16(state.registers.d, state.registers.e);
      utils::write_memory(state, addr, state.registers.a);
      break;
    }

    case 0x14: {
      auto old = state.registers.d++;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.d == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

    case 0x1C: {
      auto old = state.registers.e++;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.e == 0);
      utils::set_flag(state, n_flag, false);
      // If bit three overflows, i.e, 0b1111 + 0b0001
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

    case 0x20: {
      auto offset = static_cast<int8_t>(
          utils::read_memory(state, state.program_counter++));
      if (!utils::get_flag(state, definitions::z_flag)) {
        state.program_counter += offset;
        return 12;  // 3 machine cycles instead of 2
      }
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

    case 0x31: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.stack_pointer = utils::make_u16(high, low);
      break;
    }

    case 0x47: {
      state.registers.b = state.registers.a;
      break;
    }

    case 0x78: {
      state.registers.a = state.registers.b;
      break;
    }

    case 0xC3: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.program_counter = utils::make_u16(high, low);
      break;
    }

    case 0xEA: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto addr = utils::make_u16(high, low);
      utils::write_memory(state, addr, state.registers.a);
      break;
    }

    case 0xF3: {
      state.ime = false;
      break;
    }

    case 0xF7: {
      utils::rst(state, 0x30);
      break;
    }

    case 0xFF: {
      utils::rst(state, 0x38);
      break;
    }

    default:
      SPDLOG_ERROR("Unknown opcode: 0x{:02X}", opcode);
      return std::nullopt;
  }
  return instructions::opcode_table[opcode].cycle_count;
}
