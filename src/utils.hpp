#ifndef GB_DMG_EMULATOR_UTILS_HPP
#define GB_DMG_EMULATOR_UTILS_HPP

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

namespace gbdmg::utils {
struct DataRange {
  size_t start{0};
  size_t end{1};
};
void shift_left_by();
void shift_right_by();
void mask();
void cartridge_header(const std::vector<uint8_t>& data);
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

constexpr std::array<bool, 8> extract_bits(uint8_t byte) {
  std::array<bool, 8> bits{};
  for (auto i = 0; i < 8; ++i) {
    bits[i] = (byte >> (7 - i)) & 1;
  }
  return bits;
}
}  // namespace gbdmg::utils

#endif
