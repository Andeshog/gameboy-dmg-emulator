#include "utils.hpp"

#include <spdlog/spdlog.h>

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

void gbdmg::utils::dump_hex(const std::vector<uint8_t>& data,
                            const DataRange& range) {
  assert(range.end < data.size());
  SPDLOG_INFO("Dumping hex data in range [0x{:04X} - 0x{:04X}]:", range.start,
              range.end);
  for (auto i = range.start; i < range.end; ++i) {
    SPDLOG_INFO("0x{:02X}", data[i]);
  }
}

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
  assert(file_size < gbdmg::definitions::max_rom_size &&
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
  return data;
}
