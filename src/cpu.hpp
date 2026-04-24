#ifndef GB_DMG_EMULATOR_CPU_HPP
#define GB_DMG_EMULATOR_CPU_HPP

#include "definitions.hpp"
#include "utils.hpp"

namespace gbdmg::cpu {
uint8_t cpu_cycle(definitions::GameBoyState& state);
}

#endif
