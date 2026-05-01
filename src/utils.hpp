#ifndef GB_DMG_EMULATOR_UTILS_HPP
#define GB_DMG_EMULATOR_UTILS_HPP

#include <spdlog/spdlog.h>
#include <sys/types.h>

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <set>
#include <string>
#include <vector>

#include "definitions.hpp"

namespace gbdmg::utils {
struct DataRange {
  size_t start{0};
  size_t end{1};
};
void shift_left_by();
void shift_right_by();
void mask();
// TODO: Get and show the rest of the header info
void cartridge_header(const std::vector<uint8_t>& data);
std::string get_title(const std::vector<uint8_t>& data);
std::array<uint8_t, definitions::nintendo_logo_size> get_nintendo_logo(
    std::vector<uint8_t> rom);
std::vector<uint8_t> render_nintendo_logo(
    const std::array<uint8_t, definitions::nintendo_logo_size>& data);

template <typename Container>
void dump_hex(const Container& data, const DataRange& range) {
  assert(range.end < data.size());
  SPDLOG_INFO("Dumping hex data in range [0x{:04X} - 0x{:04X}]:", range.start,
              range.end);
  for (auto i = range.start; i < range.end; ++i) {
    SPDLOG_INFO("0x{:02X}", data[i]);
  }
}

template <typename Container>
void dump_hex(const Container& data) {
  SPDLOG_INFO("Dumping all hex data");
  std::ranges::for_each(data, [](auto byte) { SPDLOG_INFO("0x{:02X}", byte); });
}

void disassemble(const std::vector<uint8_t>& data, const DataRange& range);
std::expected<std::vector<uint8_t>, std::string> load_rom_from_file(
    const std::filesystem::path& filepath);
constexpr uint8_t extract_high_nibble(uint8_t byte) {
  // CLANG-FORMAT-OFF
  // example byte: 0xCE = 1100 1110
  // 1. shift right by 4:
  // --> 0000 1100
  // 2. mask the first four bits with 0xF = 0000 1111
  //     0000 1100
  //   & 0000 1111
  //  -> 0000 1100
  // CLANG-FORMAT-ON
  auto shifted_byte = byte >> 4;
  auto masked_byte = shifted_byte & 0xF;
  return masked_byte;
}

constexpr uint8_t extract_low_nibble(uint8_t byte) {
  // CLANG-FORMAT-OFF
  // example byte: 0xCE = 1100 1110
  // 1. mask the first four bits with 0xF = 0000 1111
  //     1100 1110
  //   & 0000 1111
  //  -> 0000 1110
  // CLANG-FORMAT-ON
  auto masked_byte = byte & 0xF;
  return masked_byte;
}

constexpr uint8_t extract_high(uint16_t bytes) { return (bytes >> 8) & 0xFF; }
constexpr uint8_t extract_low(uint16_t bytes) { return bytes & 0xFF; }

constexpr std::array<bool, 8> extract_bits(uint8_t byte) {
  std::array<bool, 8> bits{};
  for (auto i = 0; i < 8; ++i) {
    bits[i] = (byte >> (7 - i)) & 1;
  }
  return bits;
}

constexpr void set_flag(definitions::GameBoyState& state, uint8_t flag,
                        bool condition_true) {
  if (condition_true) {
    state.registers.f |= flag;
  } else {
    // force flag addr to zero by anding with the "inverse" bit of flag
    state.registers.f &= ~flag;
  }
}

constexpr uint8_t get_flag(definitions::GameBoyState& state, uint8_t flag) {
  return (state.registers.f & flag) != 0;
}

constexpr uint8_t shift_right_local(definitions::GameBoyState& state,
                                    uint8_t value) {
  using namespace definitions;
  set_flag(state, c_flag, value & first_bit_mask);
  auto result = value >> 1;
  set_flag(state, z_flag, result == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  return result;
}

constexpr uint8_t rotate_right(definitions::GameBoyState& state,
                               uint8_t value) {
  using namespace definitions;
  auto old_carry_flag = get_flag(state, c_flag);
  set_flag(state, c_flag, value & first_bit_mask);
  auto result = value >> 1;
  result |= static_cast<uint8_t>(old_carry_flag << 7);
  set_flag(state, z_flag, result == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  return result;
}

constexpr uint8_t get_cartridge_type(const std::vector<uint8_t>& rom) {
  assert(rom.size() > definitions::cartridge_type_addr);
  return rom[definitions::cartridge_type_addr];
}

constexpr uint16_t make_u16(uint8_t high, uint8_t low) {
  return (high << 8) | low;
}

constexpr bool half_carry_add8(uint8_t a, uint8_t b, uint8_t carry = 0) {
  return ((a & 0x0F) + (b & 0x0F) + carry) > 0x0F;
}

constexpr bool carry_add8(uint8_t a, uint8_t b, uint8_t carry = 0) {
  return static_cast<uint16_t>(a) + b + carry > 0xFF;
}

constexpr bool half_carry_sub8(uint8_t a, uint8_t b, uint8_t carry = 0) {
  return (a & 0x0F) < ((b & 0x0F) + carry);
}

constexpr bool carry_sub8(uint8_t a, uint8_t b, uint8_t carry = 0) {
  return a < (static_cast<uint16_t>(b) + carry);
}

constexpr bool half_carry_add16(uint16_t a, uint16_t b) {
  return ((a & 0x0FFF) + (b & 0x0FFF)) > 0x0FFF;
}

constexpr bool carry_add16(uint16_t a, uint16_t b) {
  return static_cast<uint32_t>(a) + b > 0xFFFF;
}

constexpr uint8_t read_memory(definitions::GameBoyState& state, uint16_t addr) {
  // https://gbdev.io/pandocs/Memory_Map.html#memory-map
  using namespace gbdmg::definitions;
  if (addr <= rom_bank_end) {
    return state.rom[addr];
  }
  if (addr >= video_ram_start && addr <= video_ram_end) {
    return state.vram[addr - video_ram_start];
  }
  if (addr >= work_ram_start && addr <= work_ram_end) {
    return state.ram[addr - work_ram_start];
  }
  if (addr >= echo_ram_start && addr <= echo_ram_end) {
    return state.ram[addr - echo_ram_start];
  }
  if (addr >= oam_start && addr <= oam_end) {
    return state.oam[addr - oam_start];
  }
  if (addr >= io_start && addr <= io_end) {
    if (addr == ly_scanline_register) {
      return state.ly;
    }
    if (addr == stat_register) {
      if (state.ly >= num_scanlines_per_frame - mode1_num_scanlines) {
        return 0x01;
      }
      return 0x00;
    }
    return state.io[addr - io_start];
  }
  if (addr >= high_ram_start && addr <= high_ram_end)
    return state.hram[addr - high_ram_start];
  if (addr == interrupt_enable_register) {
    return state.ie;
  }
  return 0xFF;
}

constexpr void write_memory(definitions::GameBoyState& state, uint16_t addr,
                            uint8_t value) {
  // https://gbdev.io/pandocs/Memory_Map.html#memory-map
  using namespace gbdmg::definitions;
  if (addr <= rom_bank_end) {
    return;
  }
  if (addr >= video_ram_start && addr <= video_ram_end) {
    state.vram[addr - video_ram_start] = value;
    return;
  }
  if (addr >= work_ram_start && addr <= work_ram_end) {
    state.ram[addr - work_ram_start] = value;
    return;
  }
  if (addr >= echo_ram_start && addr <= echo_ram_end) {
    state.ram[addr - echo_ram_start] = value;
    return;
  }
  if (addr >= oam_start && addr <= oam_end) {
    state.oam[addr - oam_start] = value;
    return;
  }
  if (addr >= io_start && addr <= io_end) {
    if (addr == serial_transfer_end && (value & 0x80)) {  // 0x80 = 1<7 zeros>
      fmt::print("{}", static_cast<char>(
                           state.io[0x01]));  // Print serial transer data
    }
    state.io[addr - io_start] = value;
    return;
  }
  if (addr >= high_ram_start && addr <= high_ram_end) {
    state.hram[addr - high_ram_start] = value;
    return;
  }
  if (addr == interrupt_enable_register) {
    state.ie = value;
    return;
  }
}

constexpr void rst(definitions::GameBoyState& state, uint8_t n) {
  state.stack_pointer--;
  utils::write_memory(state, state.stack_pointer--,
                      utils::extract_high(state.program_counter));
  utils::write_memory(state, state.stack_pointer,
                      utils::extract_low(state.program_counter));
  state.program_counter = utils::make_u16(0x00, n);
}

constexpr void adc(definitions::GameBoyState& state, uint8_t value) {
  auto carry = get_flag(state, definitions::c_flag) ? 1 : 0;
  auto result = static_cast<uint16_t>(state.registers.a) + value + carry;

  set_flag(state, definitions::z_flag, (result & 0xFF) == 0);
  set_flag(state, definitions::n_flag, false);
  set_flag(state, definitions::h_flag,
           half_carry_add8(state.registers.a, value, carry));
  set_flag(state, definitions::c_flag,
           carry_add8(state.registers.a, value, carry));

  state.registers.a = static_cast<uint8_t>(result);
}

constexpr void sbc(definitions::GameBoyState& state, uint8_t value) {
  auto carry = get_flag(state, definitions::c_flag) ? 1 : 0;
  auto result = static_cast<uint16_t>(state.registers.a) - value - carry;

  set_flag(state, definitions::z_flag, (result & 0xFF) == 0);
  set_flag(state, definitions::n_flag, true);
  set_flag(state, definitions::h_flag,
           half_carry_sub8(state.registers.a, value, carry));
  set_flag(state, definitions::c_flag,
           carry_sub8(state.registers.a, value, carry));

  state.registers.a = static_cast<uint8_t>(result);
}

constexpr void add_hl(definitions::GameBoyState& state, uint16_t value) {
  auto hl = utils::make_u16(state.registers.h, state.registers.l);
  auto result = static_cast<uint32_t>(hl) + value;

  set_flag(state, definitions::n_flag, false);
  set_flag(state, definitions::h_flag, half_carry_add16(hl, value));
  set_flag(state, definitions::c_flag, carry_add16(hl, value));

  state.registers.h = extract_high(static_cast<uint16_t>(result));
  state.registers.l = extract_low(static_cast<uint16_t>(result));
}

constexpr void cp(definitions::GameBoyState& state, uint8_t value) {
  auto a = state.registers.a;
  auto result = a - value;
  set_flag(state, definitions::z_flag, result == 0);
  set_flag(state, definitions::n_flag, true);
  set_flag(state, definitions::h_flag, half_carry_sub8(a, value));
  set_flag(state, definitions::c_flag, carry_sub8(a, value));
}

constexpr uint8_t swap(definitions::GameBoyState& state, uint8_t value) {
  auto result = (extract_low_nibble(value) << 4) | extract_high_nibble(value);
  set_flag(state, definitions::z_flag, result == 0);
  set_flag(state, definitions::n_flag, false);
  set_flag(state, definitions::h_flag, false);
  set_flag(state, definitions::c_flag, false);
  return result;
}

constexpr void step_ppu(definitions::GameBoyState& state, uint8_t cycles) {
  state.ppu_cycles += cycles;
  if (state.ppu_cycles >= definitions::num_dots_per_scanline) {
    state.ppu_cycles -= definitions::num_dots_per_scanline;
    state.ly++;
    if (state.ly >= definitions::num_scanlines_per_frame) {
      state.ly = 0;
    }
  }
}

}  // namespace gbdmg::utils

#endif
