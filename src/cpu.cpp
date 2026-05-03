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

    case 0x01: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.registers.b = high;
      state.registers.c = low;
      break;
    }

    case 0x02: {
      auto bc = utils::make_u16(state.registers.b, state.registers.c);
      utils::write_memory(state, bc, state.registers.a);
      break;
    }

    case 0x03: {
      auto bc = utils::make_u16(state.registers.b, state.registers.c);
      bc++;
      state.registers.b = utils::extract_high(bc);
      state.registers.c = utils::extract_low(bc);
      break;
    }

    case 0x04: {
      auto old = state.registers.b++;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.b == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

    case 0x05: {
      auto old = state.registers.b--;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.b == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x00);
      break;
    }

    case 0x06: {
      state.registers.b = utils::read_memory(state, state.program_counter++);
      break;
    }

    case 0x07: {
      bool bit7_set = (state.registers.a >> 7) & 1;
      state.registers.a = (state.registers.a << 1) | bit7_set;
      utils::set_flag(state, definitions::z_flag, false);
      utils::set_flag(state, definitions::n_flag, false);
      utils::set_flag(state, definitions::h_flag, false);
      utils::set_flag(state, definitions::c_flag, bit7_set);
      break;
    }

    case 0x08: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto addr = utils::make_u16(high, low);
      utils::write_memory(state, addr++,
                          utils::extract_low(state.stack_pointer));
      utils::write_memory(state, addr,
                          utils::extract_high(state.stack_pointer));
      break;
    }

    case 0x09: {
      auto bc = utils::make_u16(state.registers.b, state.registers.c);
      utils::add_hl(state, bc);
      break;
    }

    case 0x0A: {
      auto bc = utils::make_u16(state.registers.b, state.registers.c);
      state.registers.a = utils::read_memory(state, bc);
      break;
    }

    case 0x0B: {
      auto bc = utils::make_u16(state.registers.b, state.registers.c);
      bc--;
      state.registers.b = utils::extract_high(bc);
      state.registers.c = utils::extract_low(bc);
      break;
    }

    case 0x0C: {
      auto old = state.registers.c++;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.c == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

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

    case 0x0F: {
      using namespace definitions;
      bool bit0_set = (state.registers.a) & first_bit_mask;
      state.registers.a = (state.registers.a >> 1) | (bit0_set << 7);
      utils::set_flag(state, z_flag, false);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, bit0_set);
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

    case 0x13: {
      auto de = utils::make_u16(state.registers.d, state.registers.e);
      de++;
      state.registers.d = utils::extract_high(de);
      state.registers.e = utils::extract_low(de);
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

    case 0x15: {
      auto old = state.registers.d--;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.d == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x00);
      break;
    }

    case 0x16: {
      state.registers.d = utils::read_memory(state, state.program_counter++);
      break;
    }

    case 0x17: {
      bool bit7_set = (state.registers.a >> 7) & 1;
      auto carry = utils::get_flag(state, definitions::c_flag);
      state.registers.a = (state.registers.a << 1) | carry;
      utils::set_flag(state, definitions::z_flag, false);
      utils::set_flag(state, definitions::n_flag, false);
      utils::set_flag(state, definitions::h_flag, false);
      utils::set_flag(state, definitions::c_flag, bit7_set);
      break;
    }

    case 0x18: {
      auto offset = static_cast<int8_t>(
          utils::read_memory(state, state.program_counter++));
      state.program_counter += offset;
      break;
    }

    case 0x19: {
      auto de = utils::make_u16(state.registers.d, state.registers.e);
      utils::add_hl(state, de);
      break;
    }

    case 0x1A: {
      auto addr = utils::make_u16(state.registers.d, state.registers.e);
      state.registers.a = utils::read_memory(state, addr);
      break;
    }

    case 0x1B: {
      auto de = utils::make_u16(state.registers.d, state.registers.e);
      de--;
      state.registers.d = utils::extract_high(de);
      state.registers.e = utils::extract_low(de);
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

    case 0x1D: {
      auto old = state.registers.e--;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.e == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0);
      break;
    }

    case 0x1E: {
      state.registers.e = utils::read_memory(state, state.program_counter++);
      break;
    }

    case 0x1F: {
      using namespace definitions;
      using namespace utils;
      auto old_carry_flag = get_flag(state, c_flag);
      set_flag(state, c_flag, state.registers.a & first_bit_mask);
      auto result = state.registers.a >> 1;
      result |= static_cast<uint8_t>(old_carry_flag << 7);
      set_flag(state, z_flag, false);
      set_flag(state, n_flag, false);
      set_flag(state, h_flag, false);
      state.registers.a = result;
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

    case 0x22: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, hl++, state.registers.a);
      state.registers.h = utils::extract_high(hl);
      state.registers.l = utils::extract_low(hl);
      break;
    }

    case 0x23: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      hl++;
      state.registers.h = utils::extract_high(hl);
      state.registers.l = utils::extract_low(hl);
      break;
    }

    case 0x24: {
      auto old = state.registers.h++;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.h == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

    case 0x25: {
      auto old = state.registers.h--;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.h == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0);
      break;
    }

    case 0x26: {
      state.registers.h = utils::read_memory(state, state.program_counter++);
      break;
    }

    case 0x27: {
      // https://blog.ollien.com/posts/gb-daa/
      uint8_t a = state.registers.a;
      uint8_t correction = 0;
      bool set_carry = false;
      using utils::get_flag;
      using utils::set_flag;
      using namespace definitions;

      if (get_flag(state, h_flag) ||
          (!get_flag(state, n_flag) && (a & 0x0F) > 9)) {
        correction |= 0x06;
      }

      if (get_flag(state, c_flag) || (!get_flag(state, n_flag) && a > 0x99)) {
        correction |= 0x60;
        set_carry = true;
      }

      if (get_flag(state, n_flag)) {
        a -= correction;
      } else {
        a += correction;
      }

      set_flag(state, z_flag, a == 0);
      set_flag(state, h_flag, false);
      set_flag(state, c_flag, set_carry);

      state.registers.a = a;
      break;
    }

    case 0x28: {
      auto offset = static_cast<int8_t>(
          utils::read_memory(state, state.program_counter++));
      if (utils::get_flag(state, definitions::z_flag)) {
        state.program_counter += offset;
        return 12;
      }
      break;
    }

    case 0x29: {
      auto value = utils::make_u16(state.registers.h, state.registers.l);
      utils::add_hl(state, value);
      break;
    }
    case 0x2A: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.a = utils::read_memory(state, hl++);
      state.registers.h = utils::extract_high(hl);
      state.registers.l = utils::extract_low(hl);
      break;
    }

    case 0x2B: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      hl--;
      state.registers.h = utils::extract_high(hl);
      state.registers.l = utils::extract_low(hl);
      break;
    }

    case 0x2C: {
      auto old = state.registers.l++;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.l == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

    case 0x2D: {
      auto old = state.registers.l--;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.l == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0);
      break;
    }

    case 0x2E: {
      state.registers.l = utils::read_memory(state, state.program_counter++);
      break;
    }

    case 0x2F: {
      state.registers.a = ~state.registers.a;
      using namespace definitions;
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, true);
      break;
    }

    case 0x30: {
      auto offset = static_cast<int8_t>(
          utils::read_memory(state, state.program_counter++));
      if (!utils::get_flag(state, definitions::c_flag)) {
        state.program_counter += offset;
        return 12;
      }
      break;
    }

    case 0x31: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.stack_pointer = utils::make_u16(high, low);
      break;
    }

    case 0x32: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, hl--, state.registers.a);
      state.registers.h = utils::extract_high(hl);
      state.registers.l = utils::extract_low(hl);
      break;
    }

    case 0x33: {
      state.stack_pointer++;
      break;
    }

    case 0x34: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto old = utils::read_memory(state, hl);
      auto result = static_cast<uint8_t>(old + 1);
      utils::write_memory(state, hl, result);
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

    case 0x35: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto old = utils::read_memory(state, hl);
      auto result = static_cast<uint8_t>(old - 1);
      utils::write_memory(state, hl, result);
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0);
      break;
    }

    case 0x36: {
      auto n = utils::read_memory(state, state.program_counter++);
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, hl, n);
      break;
    }

    case 0x37: {
      utils::set_flag(state, definitions::n_flag, false);
      utils::set_flag(state, definitions::h_flag, false);
      utils::set_flag(state, definitions::c_flag, true);
      break;
    }

    case 0x38: {
      auto offset = static_cast<int8_t>(
          utils::read_memory(state, state.program_counter++));
      if (utils::get_flag(state, definitions::c_flag)) {
        state.program_counter += offset;
        return 12;
      }
      break;
    }

    case 0x39: {
      utils::add_hl(state, state.stack_pointer);
      break;
    }

    case 0x3A: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.a = utils::read_memory(state, hl--);
      state.registers.h = utils::extract_high(hl);
      state.registers.l = utils::extract_low(hl);
      break;
    }

    case 0x3B: {
      state.stack_pointer--;
      break;
    }

    case 0x3C: {
      auto old = state.registers.a++;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.a == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x0F);
      break;
    }

    case 0x3D: {
      auto old = state.registers.a--;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.a == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (old & 0x0F) == 0x00);
      break;
    }

    case 0x3E: {
      state.registers.a = utils::read_memory(state, state.program_counter++);
      break;
    }

    case 0x3F: {
      utils::set_flag(state, definitions::n_flag, false);
      utils::set_flag(state, definitions::h_flag, false);
      auto c_flag = utils::get_flag(state, definitions::c_flag);
      utils::set_flag(state, definitions::c_flag, !c_flag);
      break;
    }

    case 0x40: {
      state.registers.b = state.registers.b;
      break;
    }

    case 0x41: {
      state.registers.b = state.registers.c;
      break;
    }

    case 0x42: {
      state.registers.b = state.registers.d;
      break;
    }

    case 0x43: {
      state.registers.b = state.registers.e;
      break;
    }

    case 0x44: {
      state.registers.b = state.registers.h;
      break;
    }

    case 0x45: {
      state.registers.b = state.registers.l;
      break;
    }

    case 0x46: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.b = utils::read_memory(state, hl);
      break;
    }

    case 0x47: {
      state.registers.b = state.registers.a;
      break;
    }

    case 0x48: {
      state.registers.c = state.registers.b;
      break;
    }

    case 0x49: {
      state.registers.c = state.registers.c;
      break;
    }

    case 0x4A: {
      state.registers.c = state.registers.d;
      break;
    }

    case 0x4B: {
      state.registers.c = state.registers.e;
      break;
    }

    case 0x4C: {
      state.registers.c = state.registers.h;
      break;
    }

    case 0x4D: {
      state.registers.c = state.registers.l;
      break;
    }

    case 0x4E: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.c = utils::read_memory(state, hl);
      break;
    }

    case 0x4F: {
      state.registers.c = state.registers.a;
      break;
    }

    case 0x50: {
      state.registers.d = state.registers.b;
      break;
    }

    case 0x51: {
      state.registers.d = state.registers.c;
      break;
    }
    case 0x52: {
      state.registers.d = state.registers.d;
      break;
    }
    case 0x53: {
      state.registers.d = state.registers.e;
      break;
    }
    case 0x54: {
      state.registers.d = state.registers.h;
      break;
    }

    case 0x55: {
      state.registers.d = state.registers.l;
      break;
    }
    case 0x56: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.d = utils::read_memory(state, hl);
      break;
    }

    case 0x57: {
      state.registers.d = state.registers.a;
      break;
    }

    case 0x58: {
      state.registers.e = state.registers.b;
      break;
    }

    case 0x59: {
      state.registers.e = state.registers.c;
      break;
    }

    case 0x5A: {
      state.registers.e = state.registers.d;
      break;
    }

    case 0x5B: {
      state.registers.e = state.registers.e;
      break;
    }

    case 0x5C: {
      state.registers.e = state.registers.h;
      break;
    }

    case 0x5D: {
      state.registers.e = state.registers.l;
      break;
    }

    case 0x5E: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.e = utils::read_memory(state, hl);
      break;
    }

    case 0x5F: {
      state.registers.e = state.registers.a;
      break;
    }

    case 0x60: {
      state.registers.h = state.registers.b;
      break;
    }

    case 0x61: {
      state.registers.h = state.registers.c;
      break;
    }

    case 0x62: {
      state.registers.h = state.registers.d;
      break;
    }

    case 0x63: {
      state.registers.h = state.registers.e;
      break;
    }

    case 0x64: {
      state.registers.h = state.registers.h;
      break;
    }

    case 0x65: {
      state.registers.h = state.registers.l;
      break;
    }

    case 0x66: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.h = utils::read_memory(state, hl);
      break;
    }

    case 0x67: {
      state.registers.h = state.registers.a;
      break;
    }

    case 0x68: {
      state.registers.l = state.registers.b;
      break;
    }

    case 0x69: {
      state.registers.l = state.registers.c;
      break;
    }

    case 0x6A: {
      state.registers.l = state.registers.d;
      break;
    }

    case 0x6B: {
      state.registers.l = state.registers.e;
      break;
    }

    case 0x6C: {
      state.registers.l = state.registers.h;
      break;
    }

    case 0x6D: {
      state.registers.l = state.registers.l;
      break;
    }

    case 0x6E: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.l = utils::read_memory(state, hl);
      break;
    }

    case 0x6F: {
      state.registers.l = state.registers.a;
      break;
    }

    case 0x70: {
      auto addr = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, addr, state.registers.b);
      break;
    }

    case 0x71: {
      auto addr = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, addr, state.registers.c);
      break;
    }

    case 0x72: {
      auto addr = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, addr, state.registers.d);
      break;
    }

    case 0x73: {
      auto addr = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, addr, state.registers.e);
      break;
    }

    case 0x74: {
      auto addr = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, addr, state.registers.h);
      break;
    }

    case 0x75: {
      auto addr = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, addr, state.registers.l);
      break;
    }

    case 0x76: {
      state.halted = true;
      break;
    }

    case 0x77: {
      auto addr = utils::make_u16(state.registers.h, state.registers.l);
      utils::write_memory(state, addr, state.registers.a);
      break;
    }

    case 0x78: {
      state.registers.a = state.registers.b;
      break;
    }

    case 0x79: {
      state.registers.a = state.registers.c;
      break;
    }

    case 0x7A: {
      state.registers.a = state.registers.d;
      break;
    }

    case 0x7B: {
      state.registers.a = state.registers.e;
      break;
    }

    case 0x7C: {
      state.registers.a = state.registers.h;
      break;
    }

    case 0x7D: {
      state.registers.a = state.registers.l;
      break;
    }

    case 0x7E: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.registers.a = utils::read_memory(state, hl);
      break;
    }

    case 0x7F: {
      state.registers.a = state.registers.a;
      break;
    }

    case 0x80: {
      utils::add_a(state, state.registers.b);
      break;
    }

    case 0x81: {
      utils::add_a(state, state.registers.c);
      break;
    }

    case 0x82: {
      utils::add_a(state, state.registers.d);
      break;
    }

    case 0x83: {
      utils::add_a(state, state.registers.e);
      break;
    }

    case 0x84: {
      utils::add_a(state, state.registers.h);
      break;
    }

    case 0x85: {
      utils::add_a(state, state.registers.l);
      break;
    }

    case 0x86: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      utils::add_a(state, data);
      break;
    }

    case 0x87: {
      utils::add_a(state, state.registers.a);
      break;
    }

    case 0x88: {
      utils::adc(state, state.registers.b);
      break;
    }

    case 0x89: {
      utils::adc(state, state.registers.c);
      break;
    }

    case 0x8A: {
      utils::adc(state, state.registers.d);
      break;
    }

    case 0x8B: {
      utils::adc(state, state.registers.e);
      break;
    }

    case 0x8C: {
      utils::adc(state, state.registers.h);
      break;
    }

    case 0x8D: {
      utils::adc(state, state.registers.l);
      break;
    }

    case 0x8E: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      utils::adc(state, data);
      break;
    }

    case 0x8F: {
      utils::adc(state, state.registers.a);
      break;
    }

    case 0x90: {
      utils::sub_a(state, state.registers.b);
      break;
    }

    case 0x91: {
      utils::sub_a(state, state.registers.c);
      break;
    }

    case 0x92: {
      utils::sub_a(state, state.registers.d);
      break;
    }

    case 0x93: {
      utils::sub_a(state, state.registers.e);
      break;
    }

    case 0x94: {
      utils::sub_a(state, state.registers.h);
      break;
    }

    case 0x95: {
      utils::sub_a(state, state.registers.l);
      break;
    }

    case 0x96: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      utils::sub_a(state, data);
      break;
    }

    case 0x97: {
      utils::sub_a(state, state.registers.a);
      break;
    }

    case 0x98: {
      utils::sbc(state, state.registers.b);
      break;
    }

    case 0x99: {
      utils::sbc(state, state.registers.c);
      break;
    }

    case 0x9A: {
      utils::sbc(state, state.registers.d);
      break;
    }

    case 0x9B: {
      utils::sbc(state, state.registers.e);
      break;
    }

    case 0x9C: {
      utils::sbc(state, state.registers.h);
      break;
    }

    case 0x9D: {
      utils::sbc(state, state.registers.l);
      break;
    }

    case 0x9E: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      utils::sbc(state, data);
      break;
    }

    case 0x9F: {
      utils::sbc(state, state.registers.a);
      break;
    }

    case 0xA0: {
      utils::and_a(state, state.registers.b);
      break;
    }

    case 0xA1: {
      utils::and_a(state, state.registers.c);
      break;
    }

    case 0xA2: {
      utils::and_a(state, state.registers.d);
      break;
    }

    case 0xA3: {
      utils::and_a(state, state.registers.e);
      break;
    }

    case 0xA4: {
      utils::and_a(state, state.registers.h);
      break;
    }

    case 0xA5: {
      utils::and_a(state, state.registers.l);
      break;
    }

    case 0xA6: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      utils::and_a(state, data);
      break;
    }

    case 0xA7: {
      utils::and_a(state, state.registers.a);
      break;
    }

    case 0xA8: {
      auto result = state.registers.a ^ state.registers.b;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xA9: {
      auto result = state.registers.a ^ state.registers.c;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xAA: {
      auto result = state.registers.a ^ state.registers.d;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xAB: {
      auto result = state.registers.a ^ state.registers.e;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xAC: {
      auto result = state.registers.a ^ state.registers.h;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xAD: {
      auto result = state.registers.a ^ state.registers.l;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xAE: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      auto result = state.registers.a ^ data;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xAF: {
      auto result = state.registers.a ^ state.registers.a;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xB0: {
      auto result = state.registers.a | state.registers.b;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xB1: {
      auto result = state.registers.a | state.registers.c;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xB2: {
      utils::or_a(state, state.registers.d);
      break;
    }

    case 0xB3: {
      utils::or_a(state, state.registers.e);
      break;
    }

    case 0xB4: {
      utils::or_a(state, state.registers.h);
      break;
    }

    case 0xB5: {
      utils::or_a(state, state.registers.l);
      break;
    }

    case 0xB6: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      utils::or_a(state, data);
      break;
    }

    case 0xB7: {
      utils::or_a(state, state.registers.a);
      break;
    }

    case 0xB8: {
      utils::cp(state, state.registers.b);
      break;
    }

    case 0xB9: {
      utils::cp(state, state.registers.c);
      break;
    }

    case 0xBA: {
      utils::cp(state, state.registers.d);
      break;
    }

    case 0xBB: {
      utils::cp(state, state.registers.e);
      break;
    }

    case 0xBC: {
      utils::cp(state, state.registers.h);
      break;
    }

    case 0xBD: {
      utils::cp(state, state.registers.l);
      break;
    }

    case 0xBE: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      auto data = utils::read_memory(state, hl);
      utils::cp(state, data);
      break;
    }

    case 0xBF: {
      utils::cp(state, state.registers.a);
      break;
    }

    case 0xC0: {
      if (!utils::get_flag(state, definitions::z_flag)) {
        auto low = utils::read_memory(state, state.stack_pointer++);
        auto high = utils::read_memory(state, state.stack_pointer++);
        state.program_counter = utils::make_u16(high, low);
        return 20;
      }
      break;
    }

    case 0xC1: {
      auto low = utils::read_memory(state, state.stack_pointer++);
      auto high = utils::read_memory(state, state.stack_pointer++);
      state.registers.b = high;
      state.registers.c = low;
      break;
    }

    case 0xC2: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (!utils::get_flag(state, definitions::z_flag)) {
        state.program_counter = nn;
        return 16;
      }
      break;
    }

    case 0xC3: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.program_counter = utils::make_u16(high, low);
      break;
    }

    case 0xC4: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (!utils::get_flag(state, definitions::z_flag)) {
        state.stack_pointer--;
        utils::write_memory(state, state.stack_pointer--,
                            utils::extract_high(state.program_counter));
        utils::write_memory(state, state.stack_pointer,
                            utils::extract_low(state.program_counter));
        state.program_counter = nn;
        return 24;
      }
      break;
    }

    case 0xC5: {
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--, state.registers.b);
      utils::write_memory(state, state.stack_pointer, state.registers.c);
      break;
    }

    case 0xC6: {
      auto n = utils::read_memory(state, state.program_counter++);
      auto result = static_cast<uint16_t>(state.registers.a) + n;
      using namespace definitions;
      utils::set_flag(state, z_flag, (result & 0xFF) == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag,
                      ((state.registers.a & 0x0F) + (n & 0x0F)) > 0x0F);
      utils::set_flag(state, c_flag, result > 0xFF);
      state.registers.a = static_cast<uint8_t>(result);
      break;
    }

    case 0xC7: {
      auto n = 0x00;
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--,
                          utils::extract_high(state.program_counter));
      utils::write_memory(state, state.stack_pointer,
                          utils::extract_low(state.program_counter));
      state.program_counter = utils::make_u16(0x00, n);
      break;
    }

    case 0xC8: {
      if (utils::get_flag(state, definitions::z_flag)) {
        auto low = utils::read_memory(state, state.stack_pointer++);
        auto high = utils::read_memory(state, state.stack_pointer++);
        state.program_counter = utils::make_u16(high, low);
        return 20;
      }
      break;
    }

    case 0xC9: {
      auto low = utils::read_memory(state, state.stack_pointer++);
      auto high = utils::read_memory(state, state.stack_pointer++);
      state.program_counter = utils::make_u16(high, low);
      break;
    }

    case 0xCA: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (utils::get_flag(state, definitions::z_flag)) {
        state.program_counter = nn;
        return 16;
      }
      break;
    }

    case 0xCC: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (utils::get_flag(state, definitions::z_flag)) {
        state.stack_pointer--;
        utils::write_memory(state, state.stack_pointer--,
                            utils::extract_high(state.program_counter));
        utils::write_memory(state, state.stack_pointer,
                            utils::extract_low(state.program_counter));
        state.program_counter = nn;
        return 24;
      }
      break;
    }

    case 0xCD: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--,
                          utils::extract_high(state.program_counter));
      utils::write_memory(state, state.stack_pointer,
                          utils::extract_low(state.program_counter));
      state.program_counter = utils::make_u16(high, low);
      break;
    }

    case 0xCE: {
      auto n = utils::read_memory(state, state.program_counter++);
      utils::adc(state, n);
      break;
    }

    case 0xCF: {
      auto n = 0x08;
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--,
                          utils::extract_high(state.program_counter));
      utils::write_memory(state, state.stack_pointer,
                          utils::extract_low(state.program_counter));
      state.program_counter = utils::make_u16(0x00, n);
      break;
    }

    case 0xD0: {
      if (!utils::get_flag(state, definitions::c_flag)) {
        auto low = utils::read_memory(state, state.stack_pointer++);
        auto high = utils::read_memory(state, state.stack_pointer++);
        state.program_counter = utils::make_u16(high, low);
        return 20;
      }
      break;
    }

    case 0xD1: {
      auto low = utils::read_memory(state, state.stack_pointer++);
      auto high = utils::read_memory(state, state.stack_pointer++);
      state.registers.d = high;
      state.registers.e = low;
      break;
    }

    case 0xD2: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (!utils::get_flag(state, definitions::c_flag)) {
        state.program_counter = nn;
        return 16;
      }
      break;
    }

    case 0xD4: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (!utils::get_flag(state, definitions::c_flag)) {
        state.stack_pointer--;
        utils::write_memory(state, state.stack_pointer--,
                            utils::extract_high(state.program_counter));
        utils::write_memory(state, state.stack_pointer,
                            utils::extract_low(state.program_counter));
        state.program_counter = nn;
        return 24;
      }
      break;
    }

    case 0xD5: {
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--, state.registers.d);
      utils::write_memory(state, state.stack_pointer, state.registers.e);
      break;
    }

    case 0xD6: {
      auto n = utils::read_memory(state, state.program_counter++);
      auto result = static_cast<uint16_t>(state.registers.a) - n;
      using namespace definitions;
      utils::set_flag(state, z_flag, (result & 0xFF) == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (state.registers.a & 0x0F) < (n & 0x0F));
      utils::set_flag(state, c_flag, state.registers.a < n);
      state.registers.a = static_cast<uint8_t>(result);
      break;
    }

    case 0xD7: {
      auto n = 0x10;
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--,
                          utils::extract_high(state.program_counter));
      utils::write_memory(state, state.stack_pointer,
                          utils::extract_low(state.program_counter));
      state.program_counter = utils::make_u16(0x00, n);
      break;
    }

    case 0xD8: {
      if (utils::get_flag(state, definitions::c_flag)) {
        auto low = utils::read_memory(state, state.stack_pointer++);
        auto high = utils::read_memory(state, state.stack_pointer++);
        state.program_counter = utils::make_u16(high, low);
        return 20;
      }
      break;
    }

    case 0xD9: {
      auto low = utils::read_memory(state, state.stack_pointer++);
      auto high = utils::read_memory(state, state.stack_pointer++);
      state.program_counter = utils::make_u16(high, low);
      state.ime = true;
      break;
    }

    case 0xDA: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (utils::get_flag(state, definitions::c_flag)) {
        state.program_counter = nn;
        return 16;
      }
      break;
    }

    case 0xDC: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto nn = utils::make_u16(high, low);
      if (utils::get_flag(state, definitions::c_flag)) {
        state.stack_pointer--;
        utils::write_memory(state, state.stack_pointer--,
                            utils::extract_high(state.program_counter));
        utils::write_memory(state, state.stack_pointer,
                            utils::extract_low(state.program_counter));
        state.program_counter = nn;
        return 24;
      }
      break;
    }

    case 0xDE: {
      auto n = utils::read_memory(state, state.program_counter++);
      utils::sbc(state, n);
      break;
    }

    case 0xDF: {
      auto n = 0x18;
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--,
                          utils::extract_high(state.program_counter));
      utils::write_memory(state, state.stack_pointer,
                          utils::extract_low(state.program_counter));
      state.program_counter = utils::make_u16(0x00, n);
      break;
    }

    case 0xE0: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto addr = utils::make_u16(0xFF, low);
      utils::write_memory(state, addr, state.registers.a);
      break;
    }

    case 0xE1: {
      auto low = utils::read_memory(state, state.stack_pointer++);
      auto high = utils::read_memory(state, state.stack_pointer++);
      state.registers.h = high;
      state.registers.l = low;
      break;
    }

    case 0xE2: {
      auto addr = utils::make_u16(0xFF, state.registers.c);
      utils::write_memory(state, addr, state.registers.a);
      break;
    }

    case 0xE5: {
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--, state.registers.h);
      utils::write_memory(state, state.stack_pointer, state.registers.l);
      break;
    }

    case 0xE6: {
      auto n = utils::read_memory(state, state.program_counter++);
      auto result = state.registers.a & n;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, true);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xE7: {
      auto n = 0x20;
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--,
                          utils::extract_high(state.program_counter));
      utils::write_memory(state, state.stack_pointer,
                          utils::extract_low(state.program_counter));
      state.program_counter = utils::make_u16(0x00, n);
      break;
    }

    case 0xE8: {
      auto offset = static_cast<int8_t>(
          utils::read_memory(state, state.program_counter++));
      using namespace definitions;
      utils::set_flag(state, z_flag, false);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag,
                      ((state.stack_pointer & 0x0F) + (offset & 0x0F)) > 0x0F);
      utils::set_flag(state, c_flag,
                      ((state.stack_pointer & 0xFF) + (offset & 0xFF)) > 0xFF);
      state.stack_pointer += offset;
      break;
    }

    case 0xE9: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.program_counter = hl;
      break;
    }

    case 0xEA: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto addr = utils::make_u16(high, low);
      utils::write_memory(state, addr, state.registers.a);
      break;
    }

    case 0xEE: {
      auto n = utils::read_memory(state, state.program_counter++);
      state.registers.a ^= n;
      using namespace definitions;
      utils::set_flag(state, z_flag, state.registers.a == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xEF: {
      auto n = 0x28;
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--,
                          utils::extract_high(state.program_counter));
      utils::write_memory(state, state.stack_pointer,
                          utils::extract_low(state.program_counter));
      state.program_counter = utils::make_u16(0x00, n);
      break;
    }

    case 0xF0: {
      auto n = utils::read_memory(state, state.program_counter++);
      state.registers.a = utils::read_memory(state, utils::make_u16(0xFF, n));
      break;
    }

    case 0xF1: {
      auto low = utils::read_memory(state, state.stack_pointer++);
      auto high = utils::read_memory(state, state.stack_pointer++);
      state.registers.a = high;
      state.registers.f = low & 0xF0;
      break;
    }

    case 0xF2: {
      auto addr = utils::make_u16(0xFF, state.registers.c);
      state.registers.a = utils::read_memory(state, addr);
      break;
    }

    case 0xF3: {
      state.ime = false;
      state.ime_pending = false;
      break;
    }

    case 0xF5: {
      state.stack_pointer--;
      utils::write_memory(state, state.stack_pointer--, state.registers.a);
      utils::write_memory(state, state.stack_pointer, state.registers.f);
      break;
    }

    case 0xF6: {
      auto n = utils::read_memory(state, state.program_counter++);
      auto result = state.registers.a | n;
      state.registers.a = result;
      using namespace definitions;
      utils::set_flag(state, z_flag, result == 0);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag, false);
      utils::set_flag(state, c_flag, false);
      break;
    }

    case 0xF7: {
      utils::rst(state, 0x30);
      break;
    }

    case 0xF8: {
      auto offset = static_cast<int8_t>(
          utils::read_memory(state, state.program_counter++));
      using namespace definitions;
      utils::set_flag(state, z_flag, false);
      utils::set_flag(state, n_flag, false);
      utils::set_flag(state, h_flag,
                      ((state.stack_pointer & 0x0F) + (offset & 0x0F)) > 0x0F);
      utils::set_flag(state, c_flag,
                      ((state.stack_pointer & 0xFF) + (offset & 0xFF)) > 0xFF);
      auto result = state.stack_pointer + offset;
      state.registers.h = utils::extract_high(result);
      state.registers.l = utils::extract_low(result);
      break;
    }

    case 0xF9: {
      auto hl = utils::make_u16(state.registers.h, state.registers.l);
      state.stack_pointer = hl;
      break;
    }

    case 0xFA: {
      auto low = utils::read_memory(state, state.program_counter++);
      auto high = utils::read_memory(state, state.program_counter++);
      auto addr = utils::make_u16(high, low);
      state.registers.a = utils::read_memory(state, addr);
      break;
    }

    case 0xFB: {
      state.ime_pending = true;
      break;
    }

    case 0xFE: {
      auto n = utils::read_memory(state, state.program_counter++);
      auto result = static_cast<uint16_t>(state.registers.a) - n;
      using namespace definitions;
      utils::set_flag(state, z_flag, (result & 0xFF) == 0);
      utils::set_flag(state, n_flag, true);
      utils::set_flag(state, h_flag, (state.registers.a & 0x0F) < (n & 0x0F));
      utils::set_flag(state, c_flag, state.registers.a < n);
      break;
    }

    case 0xFF: {
      utils::rst(state, 0x38);
      break;
    }

    case 0xCB: {
      auto cb_opcode = utils::read_memory(state, state.program_counter++);
      switch (cb_opcode) {
        case 0x00: {
          state.registers.b =
              utils::rotate_left_circular(state, state.registers.b);
          break;
        }
        case 0x01: {
          state.registers.c =
              utils::rotate_left_circular(state, state.registers.c);
          break;
        }
        case 0x02: {
          state.registers.d =
              utils::rotate_left_circular(state, state.registers.d);
          break;
        }
        case 0x03: {
          state.registers.e =
              utils::rotate_left_circular(state, state.registers.e);
          break;
        }
        case 0x04: {
          state.registers.h =
              utils::rotate_left_circular(state, state.registers.h);
          break;
        }
        case 0x05: {
          state.registers.l =
              utils::rotate_left_circular(state, state.registers.l);
          break;
        }
        case 0x06: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::rotate_left_circular(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x07: {
          state.registers.a =
              utils::rotate_left_circular(state, state.registers.a);
          break;
        }
        case 0x08: {
          state.registers.b =
              utils::rotate_right_circular(state, state.registers.b);
          break;
        }
        case 0x09: {
          state.registers.c =
              utils::rotate_right_circular(state, state.registers.c);
          break;
        }
        case 0x0A: {
          state.registers.d =
              utils::rotate_right_circular(state, state.registers.d);
          break;
        }
        case 0x0B: {
          state.registers.e =
              utils::rotate_right_circular(state, state.registers.e);
          break;
        }
        case 0x0C: {
          state.registers.h =
              utils::rotate_right_circular(state, state.registers.h);
          break;
        }
        case 0x0D: {
          state.registers.l =
              utils::rotate_right_circular(state, state.registers.l);
          break;
        }
        case 0x0E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::rotate_right_circular(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x0F: {
          state.registers.a =
              utils::rotate_right_circular(state, state.registers.a);
          break;
        }
        case 0x10: {
          state.registers.b = utils::rotate_left(state, state.registers.b);
          break;
        }
        case 0x11: {
          state.registers.c = utils::rotate_left(state, state.registers.c);
          break;
        }
        case 0x12: {
          state.registers.d = utils::rotate_left(state, state.registers.d);
          break;
        }
        case 0x13: {
          state.registers.e = utils::rotate_left(state, state.registers.e);
          break;
        }
        case 0x14: {
          state.registers.h = utils::rotate_left(state, state.registers.h);
          break;
        }
        case 0x15: {
          state.registers.l = utils::rotate_left(state, state.registers.l);
          break;
        }
        case 0x16: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::rotate_left(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x17: {
          state.registers.a = utils::rotate_left(state, state.registers.a);
          break;
        }
        case 0x18: {
          state.registers.b = utils::rotate_right(state, state.registers.b);
          break;
        }
        case 0x19: {
          state.registers.c = utils::rotate_right(state, state.registers.c);
          break;
        }
        case 0x1A: {
          state.registers.d = utils::rotate_right(state, state.registers.d);
          break;
        }
        case 0x1B: {
          state.registers.e = utils::rotate_right(state, state.registers.e);
          break;
        }
        case 0x1C: {
          state.registers.h = utils::rotate_right(state, state.registers.h);
          break;
        }
        case 0x1D: {
          state.registers.l = utils::rotate_right(state, state.registers.l);
          break;
        }
        case 0x1E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::rotate_right(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x1F: {
          state.registers.a = utils::rotate_right(state, state.registers.a);
          break;
        }
        case 0x20: {
          state.registers.b =
              utils::shift_left_arithmetic(state, state.registers.b);
          break;
        }
        case 0x21: {
          state.registers.c =
              utils::shift_left_arithmetic(state, state.registers.c);
          break;
        }
        case 0x22: {
          state.registers.d =
              utils::shift_left_arithmetic(state, state.registers.d);
          break;
        }
        case 0x23: {
          state.registers.e =
              utils::shift_left_arithmetic(state, state.registers.e);
          break;
        }
        case 0x24: {
          state.registers.h =
              utils::shift_left_arithmetic(state, state.registers.h);
          break;
        }
        case 0x25: {
          state.registers.l =
              utils::shift_left_arithmetic(state, state.registers.l);
          break;
        }
        case 0x26: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::shift_left_arithmetic(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x27: {
          state.registers.a =
              utils::shift_left_arithmetic(state, state.registers.a);
          break;
        }
        case 0x28: {
          state.registers.b =
              utils::shift_right_arithmetic(state, state.registers.b);
          break;
        }
        case 0x29: {
          state.registers.c =
              utils::shift_right_arithmetic(state, state.registers.c);
          break;
        }
        case 0x2A: {
          state.registers.d =
              utils::shift_right_arithmetic(state, state.registers.d);
          break;
        }
        case 0x2B: {
          state.registers.e =
              utils::shift_right_arithmetic(state, state.registers.e);
          break;
        }
        case 0x2C: {
          state.registers.h =
              utils::shift_right_arithmetic(state, state.registers.h);
          break;
        }
        case 0x2D: {
          state.registers.l =
              utils::shift_right_arithmetic(state, state.registers.l);
          break;
        }
        case 0x2E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::shift_right_arithmetic(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x2F: {
          state.registers.a =
              utils::shift_right_arithmetic(state, state.registers.a);
          break;
        }
        case 0x30: {
          state.registers.b = utils::swap(state, state.registers.b);
          break;
        }
        case 0x31: {
          state.registers.c = utils::swap(state, state.registers.c);
          break;
        }
        case 0x32: {
          state.registers.d = utils::swap(state, state.registers.d);
          break;
        }
        case 0x33: {
          state.registers.e = utils::swap(state, state.registers.e);
          break;
        }
        case 0x34: {
          state.registers.h = utils::swap(state, state.registers.h);
          break;
        }
        case 0x35: {
          state.registers.l = utils::swap(state, state.registers.l);
          break;
        }
        case 0x36: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::swap(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x37: {
          state.registers.a = utils::swap(state, state.registers.a);
          break;
        }
        case 0x38: {
          state.registers.b =
              utils::shift_right_local(state, state.registers.b);
          break;
        }
        case 0x39: {
          state.registers.c =
              utils::shift_right_local(state, state.registers.c);
          break;
        }
        case 0x3A: {
          state.registers.d =
              utils::shift_right_local(state, state.registers.d);
          break;
        }
        case 0x3B: {
          state.registers.e =
              utils::shift_right_local(state, state.registers.e);
          break;
        }
        case 0x3C: {
          state.registers.h =
              utils::shift_right_local(state, state.registers.h);
          break;
        }
        case 0x3D: {
          state.registers.l =
              utils::shift_right_local(state, state.registers.l);
          break;
        }
        case 0x3E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::shift_right_local(state, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x3F: {
          state.registers.a =
              utils::shift_right_local(state, state.registers.a);
          break;
        }
        case 0x40: {
          utils::test_bit(state, 0, state.registers.b);
          break;
        }
        case 0x41: {
          utils::test_bit(state, 0, state.registers.c);
          break;
        }
        case 0x42: {
          utils::test_bit(state, 0, state.registers.d);
          break;
        }
        case 0x43: {
          utils::test_bit(state, 0, state.registers.e);
          break;
        }
        case 0x44: {
          utils::test_bit(state, 0, state.registers.h);
          break;
        }
        case 0x45: {
          utils::test_bit(state, 0, state.registers.l);
          break;
        }
        case 0x46: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 0, data);
          break;
        }
        case 0x47: {
          utils::test_bit(state, 0, state.registers.a);
          break;
        }
        case 0x48: {
          utils::test_bit(state, 1, state.registers.b);
          break;
        }
        case 0x49: {
          utils::test_bit(state, 1, state.registers.c);
          break;
        }
        case 0x4A: {
          utils::test_bit(state, 1, state.registers.d);
          break;
        }
        case 0x4B: {
          utils::test_bit(state, 1, state.registers.e);
          break;
        }
        case 0x4C: {
          utils::test_bit(state, 1, state.registers.h);
          break;
        }
        case 0x4D: {
          utils::test_bit(state, 1, state.registers.l);
          break;
        }
        case 0x4E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 1, data);
          break;
        }
        case 0x4F: {
          utils::test_bit(state, 1, state.registers.a);
          break;
        }
        case 0x50: {
          utils::test_bit(state, 2, state.registers.b);
          break;
        }
        case 0x51: {
          utils::test_bit(state, 2, state.registers.c);
          break;
        }
        case 0x52: {
          utils::test_bit(state, 2, state.registers.d);
          break;
        }
        case 0x53: {
          utils::test_bit(state, 2, state.registers.e);
          break;
        }
        case 0x54: {
          utils::test_bit(state, 2, state.registers.h);
          break;
        }
        case 0x55: {
          utils::test_bit(state, 2, state.registers.l);
          break;
        }
        case 0x56: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 2, data);
          break;
        }
        case 0x57: {
          utils::test_bit(state, 2, state.registers.a);
          break;
        }
        case 0x58: {
          utils::test_bit(state, 3, state.registers.b);
          break;
        }
        case 0x59: {
          utils::test_bit(state, 3, state.registers.c);
          break;
        }
        case 0x5A: {
          utils::test_bit(state, 3, state.registers.d);
          break;
        }
        case 0x5B: {
          utils::test_bit(state, 3, state.registers.e);
          break;
        }
        case 0x5C: {
          utils::test_bit(state, 3, state.registers.h);
          break;
        }
        case 0x5D: {
          utils::test_bit(state, 3, state.registers.l);
          break;
        }
        case 0x5E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 3, data);
          break;
        }
        case 0x5F: {
          utils::test_bit(state, 3, state.registers.a);
          break;
        }
        case 0x60: {
          utils::test_bit(state, 4, state.registers.b);
          break;
        }
        case 0x61: {
          utils::test_bit(state, 4, state.registers.c);
          break;
        }
        case 0x62: {
          utils::test_bit(state, 4, state.registers.d);
          break;
        }
        case 0x63: {
          utils::test_bit(state, 4, state.registers.e);
          break;
        }
        case 0x64: {
          utils::test_bit(state, 4, state.registers.h);
          break;
        }
        case 0x65: {
          utils::test_bit(state, 4, state.registers.l);
          break;
        }
        case 0x66: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 4, data);
          break;
        }
        case 0x67: {
          utils::test_bit(state, 4, state.registers.a);
          break;
        }
        case 0x68: {
          utils::test_bit(state, 5, state.registers.b);
          break;
        }
        case 0x69: {
          utils::test_bit(state, 5, state.registers.c);
          break;
        }
        case 0x6A: {
          utils::test_bit(state, 5, state.registers.d);
          break;
        }
        case 0x6B: {
          utils::test_bit(state, 5, state.registers.e);
          break;
        }
        case 0x6C: {
          utils::test_bit(state, 5, state.registers.h);
          break;
        }
        case 0x6D: {
          utils::test_bit(state, 5, state.registers.l);
          break;
        }
        case 0x6E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 5, data);
          break;
        }
        case 0x6F: {
          utils::test_bit(state, 5, state.registers.a);
          break;
        }
        case 0x70: {
          utils::test_bit(state, 6, state.registers.b);
          break;
        }
        case 0x71: {
          utils::test_bit(state, 6, state.registers.c);
          break;
        }
        case 0x72: {
          utils::test_bit(state, 6, state.registers.d);
          break;
        }
        case 0x73: {
          utils::test_bit(state, 6, state.registers.e);
          break;
        }
        case 0x74: {
          utils::test_bit(state, 6, state.registers.h);
          break;
        }
        case 0x75: {
          utils::test_bit(state, 6, state.registers.l);
          break;
        }
        case 0x76: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 6, data);
          break;
        }
        case 0x77: {
          utils::test_bit(state, 6, state.registers.a);
          break;
        }
        case 0x78: {
          utils::test_bit(state, 7, state.registers.b);
          break;
        }
        case 0x79: {
          utils::test_bit(state, 7, state.registers.c);
          break;
        }
        case 0x7A: {
          utils::test_bit(state, 7, state.registers.d);
          break;
        }
        case 0x7B: {
          utils::test_bit(state, 7, state.registers.e);
          break;
        }
        case 0x7C: {
          utils::test_bit(state, 7, state.registers.h);
          break;
        }
        case 0x7D: {
          utils::test_bit(state, 7, state.registers.l);
          break;
        }
        case 0x7E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          utils::test_bit(state, 7, data);
          break;
        }
        case 0x7F: {
          utils::test_bit(state, 7, state.registers.a);
          break;
        }
        case 0x80: {
          state.registers.b = utils::reset_bit(0, state.registers.b);
          break;
        }
        case 0x81: {
          state.registers.c = utils::reset_bit(0, state.registers.c);
          break;
        }
        case 0x82: {
          state.registers.d = utils::reset_bit(0, state.registers.d);
          break;
        }
        case 0x83: {
          state.registers.e = utils::reset_bit(0, state.registers.e);
          break;
        }
        case 0x84: {
          state.registers.h = utils::reset_bit(0, state.registers.h);
          break;
        }
        case 0x85: {
          state.registers.l = utils::reset_bit(0, state.registers.l);
          break;
        }
        case 0x86: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(0, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x87: {
          state.registers.a = utils::reset_bit(0, state.registers.a);
          break;
        }
        case 0x88: {
          state.registers.b = utils::reset_bit(1, state.registers.b);
          break;
        }
        case 0x89: {
          state.registers.c = utils::reset_bit(1, state.registers.c);
          break;
        }
        case 0x8A: {
          state.registers.d = utils::reset_bit(1, state.registers.d);
          break;
        }
        case 0x8B: {
          state.registers.e = utils::reset_bit(1, state.registers.e);
          break;
        }
        case 0x8C: {
          state.registers.h = utils::reset_bit(1, state.registers.h);
          break;
        }
        case 0x8D: {
          state.registers.l = utils::reset_bit(1, state.registers.l);
          break;
        }
        case 0x8E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(1, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x8F: {
          state.registers.a = utils::reset_bit(1, state.registers.a);
          break;
        }
        case 0x90: {
          state.registers.b = utils::reset_bit(2, state.registers.b);
          break;
        }
        case 0x91: {
          state.registers.c = utils::reset_bit(2, state.registers.c);
          break;
        }
        case 0x92: {
          state.registers.d = utils::reset_bit(2, state.registers.d);
          break;
        }
        case 0x93: {
          state.registers.e = utils::reset_bit(2, state.registers.e);
          break;
        }
        case 0x94: {
          state.registers.h = utils::reset_bit(2, state.registers.h);
          break;
        }
        case 0x95: {
          state.registers.l = utils::reset_bit(2, state.registers.l);
          break;
        }
        case 0x96: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(2, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x97: {
          state.registers.a = utils::reset_bit(2, state.registers.a);
          break;
        }
        case 0x98: {
          state.registers.b = utils::reset_bit(3, state.registers.b);
          break;
        }
        case 0x99: {
          state.registers.c = utils::reset_bit(3, state.registers.c);
          break;
        }
        case 0x9A: {
          state.registers.d = utils::reset_bit(3, state.registers.d);
          break;
        }
        case 0x9B: {
          state.registers.e = utils::reset_bit(3, state.registers.e);
          break;
        }
        case 0x9C: {
          state.registers.h = utils::reset_bit(3, state.registers.h);
          break;
        }
        case 0x9D: {
          state.registers.l = utils::reset_bit(3, state.registers.l);
          break;
        }
        case 0x9E: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(3, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0x9F: {
          state.registers.a = utils::reset_bit(3, state.registers.a);
          break;
        }
        case 0xA0: {
          state.registers.b = utils::reset_bit(4, state.registers.b);
          break;
        }
        case 0xA1: {
          state.registers.c = utils::reset_bit(4, state.registers.c);
          break;
        }
        case 0xA2: {
          state.registers.d = utils::reset_bit(4, state.registers.d);
          break;
        }
        case 0xA3: {
          state.registers.e = utils::reset_bit(4, state.registers.e);
          break;
        }
        case 0xA4: {
          state.registers.h = utils::reset_bit(4, state.registers.h);
          break;
        }
        case 0xA5: {
          state.registers.l = utils::reset_bit(4, state.registers.l);
          break;
        }
        case 0xA6: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(4, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xA7: {
          state.registers.a = utils::reset_bit(4, state.registers.a);
          break;
        }
        case 0xA8: {
          state.registers.b = utils::reset_bit(5, state.registers.b);
          break;
        }
        case 0xA9: {
          state.registers.c = utils::reset_bit(5, state.registers.c);
          break;
        }
        case 0xAA: {
          state.registers.d = utils::reset_bit(5, state.registers.d);
          break;
        }
        case 0xAB: {
          state.registers.e = utils::reset_bit(5, state.registers.e);
          break;
        }
        case 0xAC: {
          state.registers.h = utils::reset_bit(5, state.registers.h);
          break;
        }
        case 0xAD: {
          state.registers.l = utils::reset_bit(5, state.registers.l);
          break;
        }
        case 0xAE: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(5, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xAF: {
          state.registers.a = utils::reset_bit(5, state.registers.a);
          break;
        }
        case 0xB0: {
          state.registers.b = utils::reset_bit(6, state.registers.b);
          break;
        }
        case 0xB1: {
          state.registers.c = utils::reset_bit(6, state.registers.c);
          break;
        }
        case 0xB2: {
          state.registers.d = utils::reset_bit(6, state.registers.d);
          break;
        }
        case 0xB3: {
          state.registers.e = utils::reset_bit(6, state.registers.e);
          break;
        }
        case 0xB4: {
          state.registers.h = utils::reset_bit(6, state.registers.h);
          break;
        }
        case 0xB5: {
          state.registers.l = utils::reset_bit(6, state.registers.l);
          break;
        }
        case 0xB6: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(6, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xB7: {
          state.registers.a = utils::reset_bit(6, state.registers.a);
          break;
        }
        case 0xB8: {
          state.registers.b = utils::reset_bit(7, state.registers.b);
          break;
        }
        case 0xB9: {
          state.registers.c = utils::reset_bit(7, state.registers.c);
          break;
        }
        case 0xBA: {
          state.registers.d = utils::reset_bit(7, state.registers.d);
          break;
        }
        case 0xBB: {
          state.registers.e = utils::reset_bit(7, state.registers.e);
          break;
        }
        case 0xBC: {
          state.registers.h = utils::reset_bit(7, state.registers.h);
          break;
        }
        case 0xBD: {
          state.registers.l = utils::reset_bit(7, state.registers.l);
          break;
        }
        case 0xBE: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::reset_bit(7, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xBF: {
          state.registers.a = utils::reset_bit(7, state.registers.a);
          break;
        }
        case 0xC0: {
          state.registers.b = utils::set_bit(0, state.registers.b);
          break;
        }
        case 0xC1: {
          state.registers.c = utils::set_bit(0, state.registers.c);
          break;
        }
        case 0xC2: {
          state.registers.d = utils::set_bit(0, state.registers.d);
          break;
        }
        case 0xC3: {
          state.registers.e = utils::set_bit(0, state.registers.e);
          break;
        }
        case 0xC4: {
          state.registers.h = utils::set_bit(0, state.registers.h);
          break;
        }
        case 0xC5: {
          state.registers.l = utils::set_bit(0, state.registers.l);
          break;
        }
        case 0xC6: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(0, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xC7: {
          state.registers.a = utils::set_bit(0, state.registers.a);
          break;
        }
        case 0xC8: {
          state.registers.b = utils::set_bit(1, state.registers.b);
          break;
        }
        case 0xC9: {
          state.registers.c = utils::set_bit(1, state.registers.c);
          break;
        }
        case 0xCA: {
          state.registers.d = utils::set_bit(1, state.registers.d);
          break;
        }
        case 0xCB: {
          state.registers.e = utils::set_bit(1, state.registers.e);
          break;
        }
        case 0xCC: {
          state.registers.h = utils::set_bit(1, state.registers.h);
          break;
        }
        case 0xCD: {
          state.registers.l = utils::set_bit(1, state.registers.l);
          break;
        }
        case 0xCE: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(1, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xCF: {
          state.registers.a = utils::set_bit(1, state.registers.a);
          break;
        }
        case 0xD0: {
          state.registers.b = utils::set_bit(2, state.registers.b);
          break;
        }
        case 0xD1: {
          state.registers.c = utils::set_bit(2, state.registers.c);
          break;
        }
        case 0xD2: {
          state.registers.d = utils::set_bit(2, state.registers.d);
          break;
        }
        case 0xD3: {
          state.registers.e = utils::set_bit(2, state.registers.e);
          break;
        }
        case 0xD4: {
          state.registers.h = utils::set_bit(2, state.registers.h);
          break;
        }
        case 0xD5: {
          state.registers.l = utils::set_bit(2, state.registers.l);
          break;
        }
        case 0xD6: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(2, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xD7: {
          state.registers.a = utils::set_bit(2, state.registers.a);
          break;
        }
        case 0xD8: {
          state.registers.b = utils::set_bit(3, state.registers.b);
          break;
        }
        case 0xD9: {
          state.registers.c = utils::set_bit(3, state.registers.c);
          break;
        }
        case 0xDA: {
          state.registers.d = utils::set_bit(3, state.registers.d);
          break;
        }
        case 0xDB: {
          state.registers.e = utils::set_bit(3, state.registers.e);
          break;
        }
        case 0xDC: {
          state.registers.h = utils::set_bit(3, state.registers.h);
          break;
        }
        case 0xDD: {
          state.registers.l = utils::set_bit(3, state.registers.l);
          break;
        }
        case 0xDE: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(3, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xDF: {
          state.registers.a = utils::set_bit(3, state.registers.a);
          break;
        }
        case 0xE0: {
          state.registers.b = utils::set_bit(4, state.registers.b);
          break;
        }
        case 0xE1: {
          state.registers.c = utils::set_bit(4, state.registers.c);
          break;
        }
        case 0xE2: {
          state.registers.d = utils::set_bit(4, state.registers.d);
          break;
        }
        case 0xE3: {
          state.registers.e = utils::set_bit(4, state.registers.e);
          break;
        }
        case 0xE4: {
          state.registers.h = utils::set_bit(4, state.registers.h);
          break;
        }
        case 0xE5: {
          state.registers.l = utils::set_bit(4, state.registers.l);
          break;
        }
        case 0xE6: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(4, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xE7: {
          state.registers.a = utils::set_bit(4, state.registers.a);
          break;
        }
        case 0xE8: {
          state.registers.b = utils::set_bit(5, state.registers.b);
          break;
        }
        case 0xE9: {
          state.registers.c = utils::set_bit(5, state.registers.c);
          break;
        }
        case 0xEA: {
          state.registers.d = utils::set_bit(5, state.registers.d);
          break;
        }
        case 0xEB: {
          state.registers.e = utils::set_bit(5, state.registers.e);
          break;
        }
        case 0xEC: {
          state.registers.h = utils::set_bit(5, state.registers.h);
          break;
        }
        case 0xED: {
          state.registers.l = utils::set_bit(5, state.registers.l);
          break;
        }
        case 0xEE: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(5, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xEF: {
          state.registers.a = utils::set_bit(5, state.registers.a);
          break;
        }
        case 0xF0: {
          state.registers.b = utils::set_bit(6, state.registers.b);
          break;
        }
        case 0xF1: {
          state.registers.c = utils::set_bit(6, state.registers.c);
          break;
        }
        case 0xF2: {
          state.registers.d = utils::set_bit(6, state.registers.d);
          break;
        }
        case 0xF3: {
          state.registers.e = utils::set_bit(6, state.registers.e);
          break;
        }
        case 0xF4: {
          state.registers.h = utils::set_bit(6, state.registers.h);
          break;
        }
        case 0xF5: {
          state.registers.l = utils::set_bit(6, state.registers.l);
          break;
        }
        case 0xF6: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(6, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xF7: {
          state.registers.a = utils::set_bit(6, state.registers.a);
          break;
        }
        case 0xF8: {
          state.registers.b = utils::set_bit(7, state.registers.b);
          break;
        }
        case 0xF9: {
          state.registers.c = utils::set_bit(7, state.registers.c);
          break;
        }
        case 0xFA: {
          state.registers.d = utils::set_bit(7, state.registers.d);
          break;
        }
        case 0xFB: {
          state.registers.e = utils::set_bit(7, state.registers.e);
          break;
        }
        case 0xFC: {
          state.registers.h = utils::set_bit(7, state.registers.h);
          break;
        }
        case 0xFD: {
          state.registers.l = utils::set_bit(7, state.registers.l);
          break;
        }
        case 0xFE: {
          auto hl = utils::make_u16(state.registers.h, state.registers.l);
          auto data = utils::read_memory(state, hl);
          auto result = utils::set_bit(7, data);
          utils::write_memory(state, hl, result);
          break;
        }
        case 0xFF: {
          state.registers.a = utils::set_bit(7, state.registers.a);
          break;
        }

        default:
          SPDLOG_ERROR("Unknown CB opcode: 0x{:02X}", cb_opcode);
          return std::nullopt;
      }
      return instructions::cb_opcode_table[cb_opcode].cycle_count;
    }

    default:
      SPDLOG_ERROR("Unknown opcode: 0x{:02X}", opcode);
      return std::nullopt;
  }
  return instructions::opcode_table[opcode].cycle_count;
}
