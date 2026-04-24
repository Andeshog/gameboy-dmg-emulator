#include "utils.hpp"

#include <spdlog/spdlog.h>

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <fstream>
#include <ios>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include "definitions.hpp"
#include "instructions.hpp"

constexpr std::string_view ascii_art = R"(
   ____                      ____                ____  __  __  ____ 
  / ___| __ _ _ __ ___   ___| __ )  ___  _   _  |  _ \|  \/  |/ ___|
 | |  _ / _` | '_ ` _ \ / _ \  _ \ / _ \| | | | | | | | |\/| | |  _ 
 | |_| | (_| | | | | | |  __/ |_) | (_) | |_| | | |_| | |  | | |_| |
  \____|\__,_|_| |_| |_|\___|____/ \___/ \__, | |____/|_|  |_|\____|
                                         |___/
)";

void gbdmg::utils::disassemble(const std::vector<uint8_t>& data,
                               const DataRange& range) {
  assert(range.end < data.size());
  SPDLOG_INFO("Disassembling data in range [0x{:04X} - 0x{:04X}]:", range.start,
              range.end);
  for (auto i = range.start; i < range.end; ++i) {
    auto opcode = data[i];
    auto opcode_info = instructions::opcode_table[opcode];
    SPDLOG_INFO("0x{:02X} - {}", opcode, opcode_info.mnemonic);
    i += opcode_info.instruction_size - 1;
  }
}

std::string gbdmg::utils::get_title(const std::vector<uint8_t>& data) {
  std::string title{};
  for (auto i = definitions::title_start; i <= definitions::title_end; ++i) {
    if (data[i] == 0x00) {
      break;  // null terminator
    }
    title += static_cast<char>(data[i]);
  }
  return title;
}

std::array<uint8_t, gbdmg::definitions::nintendo_logo_size>
gbdmg::utils::get_nintendo_logo(std::vector<uint8_t> rom) {
  std::array<uint8_t, definitions::nintendo_logo_size> nintendo_logo{};
  std::copy_n(rom.begin() + definitions::nintendo_logo_start,
              definitions::nintendo_logo_size, nintendo_logo.begin());
  return nintendo_logo;
}

std::vector<uint8_t> gbdmg::utils::render_nintendo_logo(
    const std::array<uint8_t, definitions::nintendo_logo_size>& data) {
  assert(data.size() == definitions::nintendo_logo_size &&
         "Size mismatch for nintendo logo");
  std::vector<uint8_t> output_framebuffer(
      definitions::nintendo_logo_height * definitions::nintendo_logo_width, 0);

  constexpr auto num_cols = 12;
  constexpr auto num_rows_per_half = 4;

  // Top half: rows 0-3
  for (auto col = 0; col < num_cols; ++col) {
    auto first_byte = data[col * 2];
    auto second_byte = data[col * 2 + 1];

    std::array<uint8_t, 4> nibbles = {
        extract_high_nibble(first_byte),   // row 0
        extract_low_nibble(first_byte),    // row 1
        extract_high_nibble(second_byte),  // row 2
        extract_low_nibble(second_byte),   // row 3
    };

    for (auto row = 0; row < num_rows_per_half; ++row) {
      for (auto bit = 0; bit < 4; ++bit) {
        output_framebuffer[row * 48 + col * 4 + bit] =
            (nibbles[row] >> (3 - bit)) & 1;
      }
    }
  }

  // Bottom half: rows 4-7
  for (auto col = 0; col < num_cols; ++col) {
    auto first_byte = data[24 + col * 2];
    auto second_byte = data[24 + col * 2 + 1];

    std::array<uint8_t, 4> nibbles = {
        extract_high_nibble(first_byte),
        extract_low_nibble(first_byte),
        extract_high_nibble(second_byte),
        extract_low_nibble(second_byte),
    };

    for (auto row = 0; row < num_rows_per_half; ++row) {
      for (auto bit = 0; bit < 4; ++bit) {
        output_framebuffer[(row + 4) * 48 + col * 4 + bit] =
            (nibbles[row] >> (3 - bit)) & 1;
      }
    }
  }

  return output_framebuffer;
}

std::expected<std::vector<uint8_t>, std::string>
gbdmg::utils::load_rom_from_file(const std::filesystem::path& filepath) {
  // open as binary and seek to end to get file size
  std::ifstream file(filepath, std::ios::binary | std::ios::ate);
  SPDLOG_INFO(ascii_art);
  SPDLOG_INFO(
      "\n-------------------------------------------------------\nOpened {} "
      "\nSize: {} \n-------------------------------------------------------",
      filepath.filename().string(), static_cast<std::streamsize>(file.tellg()));
  if (!file) {
    return std::unexpected("Failed to open file: " + filepath.string());
  }
  const auto file_size = file.tellg();
  assert(file_size <= gbdmg::definitions::max_rom_size &&
         "ROM size exceeds maximum allowed size");
  assert(file_size > 0 && "ROM file is empty");
  file.seekg(0, std::ios::beg);
  std::vector<uint8_t> data(static_cast<size_t>(file_size));
  static_assert(
      std::is_same_v<uint8_t, char> || std::is_same_v<uint8_t, unsigned char>,
      "uint8_t must be compatible with char for file reading");
  if (!file.read(reinterpret_cast<char*>(data.data()), file_size)) {
    return std::unexpected("Failed to read file: " + filepath.string());
  }
  SPDLOG_INFO("Game name: {}", get_title(data));
  // TODO: Support printing out the type in words
  SPDLOG_INFO("Cartridge type: {}", get_cartridge_type(data));
  return data;
}
