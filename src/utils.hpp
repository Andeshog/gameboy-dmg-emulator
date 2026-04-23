#ifndef GB_DMG_EMULATOR_UTILS_HPP
#define GB_DMG_EMULATOR_UTILS_HPP

#include <expected>
#include <filesystem>
#include <string>
#include <vector>

// TODO: fix names, return types and input
namespace gbdmg::utils {
void shift_left_by();
void shift_right_by();
void mask();
void disassemble();
std::expected<std::vector<uint8_t>, std::string> load_rom_from_file(
    const std::filesystem::path& filepath);
}  // namespace gbdmg::utils

#endif
