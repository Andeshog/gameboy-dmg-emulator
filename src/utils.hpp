#ifndef GB_DMG_EMULATOR_UTILS_HPP
#define GB_DMG_EMULATOR_UTILS_HPP

#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <string>
#include <vector>

// TODO: fix names, return types and input
namespace gbdmg::utils {
struct DataRange {
  size_t start{0};
  size_t end{1};
};
void shift_left_by();
void shift_right_by();
void mask();
void dump_hex(const std::vector<uint8_t>& data, const DataRange& range);
void disassemble(const std::vector<uint8_t>& data, const DataRange& range);
std::expected<std::vector<uint8_t>, std::string> load_rom_from_file(
    const std::filesystem::path& filepath);
}  // namespace gbdmg::utils

#endif
