#ifndef GB_DMG_EMULATOR_CPU_HPP
#define GB_DMG_EMULATOR_CPU_HPP

#include <optional>

#include "definitions.hpp"

namespace gbdmg::cpu {
std::optional<uint8_t> cpu_cycle(definitions::GameBoyState& state);
}

#endif
