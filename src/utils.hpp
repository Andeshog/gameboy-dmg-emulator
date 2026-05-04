#ifndef GB_DMG_EMULATOR_UTILS_HPP
#define GB_DMG_EMULATOR_UTILS_HPP

#include <fmt/base.h>
#include <spdlog/spdlog.h>

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <string>
#include <vector>

#include "definitions.hpp"
#include "sdl.hpp"

namespace gbdmg::utils {
struct DataRange {
  size_t start{0};
  size_t end{1};
};
// TODO: Get and show the rest of the header info
void cartridge_header(const std::vector<uint8_t>& data);
std::string get_title(const std::vector<uint8_t>& data);
std::array<uint8_t, definitions::nintendo_logo_size> get_nintendo_logo(
    std::vector<uint8_t> rom);
std::vector<uint8_t> render_nintendo_logo(
    const std::array<uint8_t, definitions::nintendo_logo_size>& data);

template <typename Container>
auto dump_hex(const Container& data, const DataRange& range) {
  assert(range.end < data.size());
  SPDLOG_INFO("Dumping hex data in range [0x{:04X} - 0x{:04X}]:", range.start,
              range.end);
  for (auto i = range.start; i < range.end; ++i) {
    fmt::print("0x{:02X} ", data[i]);
  }
  fmt::print("\n");
}

template <typename Container>
auto dump_hex(const Container& data) {
  SPDLOG_INFO("Dumping all hex data");
  std::ranges::for_each(data, [](auto byte) { fmt::print("0x{:02X} ", byte); });
  fmt::print("\n");
}

void disassemble(const std::vector<uint8_t>& data, const DataRange& range);
std::expected<std::vector<uint8_t>, std::string> load_rom_from_file(
    const std::filesystem::path& filepath);
constexpr auto extract_high_nibble(uint8_t byte) -> uint8_t {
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

struct LcdControlFlags {
  bool bg_and_window_enable{};
  bool obj_enable{};
  bool obj_size{};
  bool bg_tile_map{};
  bool bg_and_window_tiles{};
  bool window_enable{};
  bool window_tile_map{};
  bool lcd_and_ppu_enable{};
};

constexpr auto get_lcd_control_flags(uint8_t lcdc) -> LcdControlFlags {
  using namespace definitions::lcd_control;
  auto lcdc_flags = LcdControlFlags{
      .bg_and_window_enable =
          static_cast<bool>(lcdc & bg_and_window_enable_flag),
      .obj_enable = static_cast<bool>((lcdc & obj_enable_flag) >> 1),
      .obj_size = static_cast<bool>((lcdc & obj_size_flag) >> 2),
      .bg_tile_map = static_cast<bool>((lcdc & bg_tile_map_area_flag) >> 3),
      .bg_and_window_tiles =
          static_cast<bool>((lcdc & bg_and_window_tiles_flag) >> 4),
      .window_enable = static_cast<bool>((lcdc & window_enable_flag) >> 5),
      .window_tile_map = static_cast<bool>((lcdc & window_tile_map_flag) >> 6),
      .lcd_and_ppu_enable =
          static_cast<bool>((lcdc & lcd_and_ppu_enable_flag) >> 7)};
  return lcdc_flags;
}

constexpr auto extract_low_nibble(uint8_t byte) -> uint8_t {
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

constexpr auto extract_high(uint16_t bytes) -> uint8_t {
  return (bytes >> 8) & 0xFF;
}
constexpr auto extract_low(uint16_t bytes) -> uint8_t { return bytes & 0xFF; }

constexpr auto extract_bits(uint8_t byte) -> std::array<bool, 8> {
  std::array<bool, 8> bits{};
  for (auto i = 0; i < 8; ++i) {
    bits[i] = (byte >> (7 - i)) & 1;
  }
  return bits;
}

constexpr auto set_flag(definitions::GameBoyState& state, uint8_t flag,
                        bool condition_true) {
  if (condition_true) {
    state.registers.f |= flag;
  } else {
    // force flag addr to zero by anding with the "inverse" bit of flag
    state.registers.f &= ~flag;
  }
}

constexpr auto get_flag(definitions::GameBoyState& state, uint8_t flag)
    -> uint8_t {
  return (state.registers.f & flag) != 0;
}

constexpr auto shift_right_local(definitions::GameBoyState& state,
                                 uint8_t value) -> uint8_t {
  using namespace definitions;
  set_flag(state, c_flag, value & first_bit_mask);
  auto result = value >> 1;
  set_flag(state, z_flag, result == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  return result;
}

constexpr auto rotate_right(definitions::GameBoyState& state, uint8_t value)
    -> uint8_t {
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

constexpr auto rotate_right_circular(definitions::GameBoyState& state,
                                     uint8_t value) -> uint8_t {
  using namespace definitions;
  auto bit0_set = value & first_bit_mask;
  auto result = (value >> 1) | (bit0_set << 7);
  set_flag(state, z_flag, result == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  set_flag(state, c_flag, bit0_set);
  return result;
}

constexpr auto rotate_left(definitions::GameBoyState& state, uint8_t value)
    -> uint8_t {
  using namespace definitions;
  auto old_carry_value = get_flag(state, c_flag);
  auto bit7_set = value & last_bit_mask;
  auto result = (value << 1) | old_carry_value;
  set_flag(state, z_flag, (result & 0xFF) == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  set_flag(state, c_flag, bit7_set);
  return result;
}

constexpr auto rotate_left_circular(definitions::GameBoyState& state,
                                    uint8_t value) -> uint8_t {
  using namespace definitions;
  auto bit7_set = value & last_bit_mask;
  auto result = (value << 1) | (bit7_set >> 7);
  set_flag(state, z_flag, (result & 0xFF) == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  set_flag(state, c_flag, bit7_set);
  return result;
}

constexpr auto shift_left_arithmetic(definitions::GameBoyState& state,
                                     uint8_t value) -> uint8_t {
  using namespace definitions;
  auto bit7_set = value & last_bit_mask;
  auto result = static_cast<uint8_t>(value << 1);
  set_flag(state, z_flag, result == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  set_flag(state, c_flag, bit7_set);
  return result;
}

constexpr auto shift_right_arithmetic(definitions::GameBoyState& state,
                                      uint8_t value) -> uint8_t {
  using namespace definitions;
  auto bit0_set = value & first_bit_mask;
  auto bit7 = value & last_bit_mask;
  auto result = (value >> 1) | bit7;
  set_flag(state, z_flag, result == 0);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, false);
  set_flag(state, c_flag, bit0_set);
  return result;
}

constexpr auto test_bit(definitions::GameBoyState& state, size_t bit_index,
                        uint8_t reg) {
  using namespace definitions;
  // shift so target bit is the first bit
  bool is_bit_set = (reg >> bit_index) & first_bit_mask;
  set_flag(state, z_flag, is_bit_set == false);
  set_flag(state, n_flag, false);
  set_flag(state, h_flag, true);
}

constexpr auto reset_bit(size_t bit_index, uint8_t reg) -> uint8_t {
  return reg & ~(1 << bit_index);
}

constexpr auto set_bit(size_t bit_index, uint8_t reg) -> uint8_t {
  return reg | (1 << bit_index);
}

constexpr auto get_cartridge_type(const std::vector<uint8_t>& rom) -> uint8_t {
  assert(rom.size() > definitions::cartridge_type_addr);
  return rom[definitions::cartridge_type_addr];
}

constexpr auto make_u16(uint8_t high, uint8_t low) -> uint16_t {
  return (high << 8) | low;
}

constexpr auto half_carry_add8(uint8_t a, uint8_t b, uint8_t carry = 0)
    -> bool {
  return ((a & 0x0F) + (b & 0x0F) + carry) > 0x0F;
}

constexpr auto carry_add8(uint8_t a, uint8_t b, uint8_t carry = 0) -> bool {
  return static_cast<uint16_t>(a) + b + carry > 0xFF;
}

constexpr auto half_carry_sub8(uint8_t a, uint8_t b, uint8_t carry = 0)
    -> bool {
  return (a & 0x0F) < ((b & 0x0F) + carry);
}

constexpr auto carry_sub8(uint8_t a, uint8_t b, uint8_t carry = 0) -> bool {
  return a < (static_cast<uint16_t>(b) + carry);
}

constexpr auto half_carry_add16(uint16_t a, uint16_t b) -> bool {
  return ((a & 0x0FFF) + (b & 0x0FFF)) > 0x0FFF;
}

constexpr auto carry_add16(uint16_t a, uint16_t b) -> bool {
  return static_cast<uint32_t>(a) + b > 0xFFFF;
}

constexpr auto read_memory(definitions::GameBoyState& state, uint16_t addr)
    -> uint8_t {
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

constexpr auto write_memory(definitions::GameBoyState& state, uint16_t addr,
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
    if ((addr - io_start) == div_register) {
      state.div_counter = 0x00;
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

constexpr auto rst(definitions::GameBoyState& state, uint8_t n) {
  state.stack_pointer--;
  utils::write_memory(state, state.stack_pointer--,
                      utils::extract_high(state.program_counter));
  utils::write_memory(state, state.stack_pointer,
                      utils::extract_low(state.program_counter));
  state.program_counter = utils::make_u16(0x00, n);
}

constexpr auto adc(definitions::GameBoyState& state, uint8_t value) {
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

constexpr auto sbc(definitions::GameBoyState& state, uint8_t value) {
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

constexpr auto or_a(definitions::GameBoyState& state, uint8_t value) {
  auto result = state.registers.a | value;
  state.registers.a = result;
  using namespace definitions;
  utils::set_flag(state, z_flag, (result & 0xFF) == 0);
  utils::set_flag(state, n_flag, false);
  utils::set_flag(state, h_flag, false);
  utils::set_flag(state, c_flag, false);
}

constexpr auto and_a(definitions::GameBoyState& state, uint8_t value) {
  auto result = state.registers.a & value;
  state.registers.a = result;
  using namespace definitions;
  utils::set_flag(state, z_flag, (result & 0xFF) == 0);
  utils::set_flag(state, n_flag, false);
  utils::set_flag(state, h_flag, true);
  utils::set_flag(state, c_flag, false);
}

constexpr auto add_a(definitions::GameBoyState& state, uint8_t value) {
  auto a = state.registers.a;
  auto result = a + value;
  state.registers.a = result;
  using namespace definitions;
  utils::set_flag(state, z_flag, (result & 0xFF) == 0);
  utils::set_flag(state, n_flag, false);
  utils::set_flag(state, h_flag, half_carry_add8(a, value));
  utils::set_flag(state, c_flag, carry_add8(a, value));
}

constexpr auto sub_a(definitions::GameBoyState& state, uint8_t value) {
  auto a = state.registers.a;
  auto result = a - value;
  state.registers.a = result;
  using namespace definitions;
  utils::set_flag(state, z_flag, (result & 0xFF) == 0);
  utils::set_flag(state, n_flag, true);
  utils::set_flag(state, h_flag, half_carry_sub8(a, value));
  utils::set_flag(state, c_flag, carry_sub8(a, value));
}

constexpr auto add_hl(definitions::GameBoyState& state, uint16_t value) {
  auto hl = utils::make_u16(state.registers.h, state.registers.l);
  auto result = static_cast<uint32_t>(hl) + value;

  set_flag(state, definitions::n_flag, false);
  set_flag(state, definitions::h_flag, half_carry_add16(hl, value));
  set_flag(state, definitions::c_flag, carry_add16(hl, value));

  state.registers.h = extract_high(static_cast<uint16_t>(result));
  state.registers.l = extract_low(static_cast<uint16_t>(result));
}

constexpr auto cp(definitions::GameBoyState& state, uint8_t value) {
  auto a = state.registers.a;
  auto result = a - value;
  set_flag(state, definitions::z_flag, (result & 0xFF) == 0);
  set_flag(state, definitions::n_flag, true);
  set_flag(state, definitions::h_flag, half_carry_sub8(a, value));
  set_flag(state, definitions::c_flag, carry_sub8(a, value));
}

constexpr auto swap(definitions::GameBoyState& state, uint8_t value)
    -> uint8_t {
  auto result = (extract_low_nibble(value) << 4) | extract_high_nibble(value);
  set_flag(state, definitions::z_flag, (result & 0xFF) == 0);
  set_flag(state, definitions::n_flag, false);
  set_flag(state, definitions::h_flag, false);
  set_flag(state, definitions::c_flag, false);
  return result;
}

constexpr auto render_scanline(
    definitions::GameBoyState& state,
    std::array<uint8_t, definitions::display_size>& framebuffer) {
  auto scanline = state.ly;
  auto lcdc = read_memory(state, definitions::lcdc_address);
  auto lcdc_flags = get_lcd_control_flags(lcdc);
  auto bgp = read_memory(state, definitions::bgp_address);
  auto scy = read_memory(state, definitions::scy_address);
  auto scx = read_memory(state, definitions::scx_address);
  auto wy = read_memory(state, definitions::wy_address);
  auto wx = read_memory(state, definitions::wx_address);
  auto tile_base_addr = 0x9800;
  auto win_tile_base_addr = 0x9800;

  if (lcdc_flags.bg_tile_map) {
    tile_base_addr = 0x9C00;
  }
  if (lcdc_flags.window_tile_map) {
    win_tile_base_addr = 0x9C00;
  }

  bool window_drawn = false;

  for (auto x = 0; x < definitions::display_width; ++x) {
    if (!lcdc_flags.bg_and_window_enable) {
      bgp = 0;
    }
    bool window_enable =
        lcdc_flags.window_enable && (scanline >= wy) && x >= (wx - 7);
    if (!window_enable) {
      // Step 1: find out the background location
      auto bg_y = (scy + scanline) % definitions::bg_height;
      auto bg_x = (scx + x) % definitions::bg_width;
      // Step 2: find tile and pixel inside tile
      auto tile_col = bg_x / 8;
      auto tile_row = bg_y / 8;
      auto pixel_x_in_tile = bg_x % 8;
      auto pixel_y_in_tile = bg_y % 8;
      // Step 3: look up the tile index in the map
      auto map_addr = tile_base_addr + tile_row * 32 + tile_col;
      auto tile_index = read_memory(state, map_addr);
      // Step 4: turn tile index into tile data
      auto tile_data_addr = 0;
      if (lcdc_flags.bg_and_window_tiles) {
        tile_data_addr = 0x8000 + tile_index * 16;
      } else {
        tile_data_addr = 0x9000 + static_cast<int8_t>(tile_index) * 16;
      }
      // Step 5: fetch the two bytes for the row of the tile
      auto low_byte = read_memory(state, tile_data_addr + pixel_y_in_tile * 2);
      auto high_byte =
          read_memory(state, tile_data_addr + pixel_y_in_tile * 2 + 1);
      // Step 6: Pull out the bit for the column
      auto bit_index = 7 - pixel_x_in_tile;
      auto color_id =
          ((high_byte >> bit_index) & 1) << 1 | ((low_byte >> bit_index) & 1);
      auto shade = (bgp >> (color_id * 2)) & 0b11;
      framebuffer[scanline * definitions::display_width + x] = shade;
      window_drawn = false;
    } else {
      auto win_y = state.window_line_counter;
      auto win_x = x - (wx - 7);
      auto tile_col = win_x / 8;
      auto tile_row = win_y / 8;
      auto pixel_x_in_tile = win_x % 8;
      auto pixel_y_in_tile = win_y % 8;
      auto map_addr = win_tile_base_addr + tile_row * 32 + tile_col;
      auto tile_index = read_memory(state, map_addr);
      auto tile_data_addr = 0;
      if (lcdc_flags.bg_and_window_tiles) {
        tile_data_addr = 0x8000 + tile_index * 16;
      } else {
        tile_data_addr = 0x9000 + static_cast<int8_t>(tile_index) * 16;
      }
      auto low_byte = read_memory(state, tile_data_addr + pixel_y_in_tile * 2);
      auto high_byte =
          read_memory(state, tile_data_addr + pixel_y_in_tile * 2 + 1);
      auto bit_index = 7 - pixel_x_in_tile;
      auto color_id =
          ((high_byte >> bit_index) & 1) << 1 | ((low_byte >> bit_index) & 1);
      auto shade = (bgp >> (color_id * 2)) & 0b11;
      framebuffer[scanline * definitions::display_width + x] = shade;
      window_drawn = true;
    }
    // OAM
    // TODO
  }
  if (window_drawn) {
    state.window_line_counter++;
  }
}

constexpr auto step_ppu(
    definitions::GameBoyState& state, uint8_t cycles,
    std::array<uint8_t, definitions::display_size>& framebuffer) {
  state.ppu_cycles += cycles;
  if (state.ppu_cycles >= definitions::num_dots_per_scanline) {
    state.ppu_cycles -= definitions::num_dots_per_scanline;

    if (state.ly < definitions::display_height) {
      render_scanline(state, framebuffer);
    }
    state.ly++;

    if (state.ly == (definitions::num_scanlines_per_frame -
                     definitions::mode1_num_scanlines)) {
      state.io[definitions::io_vblank_interrupt_addr] |= 0x01;
    }
    auto lyc = state.io[definitions::io_lyc_addr];
    auto stat = state.io[definitions::io_stat];
    if (state.ly == lyc) {
      state.io[definitions::io_stat] |= 0x04;
      if (stat & definitions::io_lcdc) {
        state.io[definitions::io_vblank_interrupt_addr] |= 0x02;
      }
    } else {
      state.io[definitions::io_stat] &= ~0x04;
    }
    if (state.ly >= definitions::num_scanlines_per_frame) {
      state.ly = 0;
      state.window_line_counter = 0;
    }
  }
}

constexpr auto step_timer(definitions::GameBoyState& state, uint8_t cycles) {
  state.div_counter += cycles;
  if (state.div_counter >= definitions::div_counter_size) {
    state.div_counter -= definitions::div_counter_size;
    state.io[definitions::div_register]++;
  }

  auto tac = state.io[definitions::tac_register];
  if (!(tac & 0x04)) {
    return;
  }

  constexpr auto speeds = std::array<uint16_t, 4>{1024, 16, 64, 256};
  auto freq = speeds[tac & 0x03];

  state.timer_counter += cycles;
  while (state.timer_counter >= freq) {
    state.timer_counter -= freq;
    state.io[definitions::tima_register]++;
    if (state.io[definitions::tima_register] == 0) {
      state.io[definitions::tima_register] =
          state.io[definitions::tma_register];
      state.io[definitions::timer_interrupt_flag] |= definitions::div_register;
    }
  }
}

}  // namespace gbdmg::utils

#endif
