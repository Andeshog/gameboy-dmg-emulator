#include "utils.hpp"

#include <cassert>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <fstream>
#include <vector>

#include "definitions.hpp"

std::expected<std::vector<uint8_t>, std::string>
gbdmg::utils::load_rom_from_file(const std::filesystem::path& filepath) {
  // open as binary and seek to end to get file size
  std::ifstream file(filepath, std::ios::binary | std::ios::ate);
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
