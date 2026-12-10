#ifndef GB_DMG_PPU_HPP
#define GB_DMG_PPU_HPP

#include <array>
#include <cstdint>

#include "definitions.hpp"
#include "utils.hpp"

namespace gbdmg {

namespace ppu_detail {

constexpr int oam_base = 0xFE00;
constexpr int oam_entry_count = 40;
constexpr int max_sprites_per_line = 10;
constexpr int obp0_address = 0xFF48;
constexpr int obp1_address = 0xFF49;

constexpr int obj_tile_base = 0x8000;

constexpr uint8_t attr_bg_priority = 0x80;
constexpr uint8_t attr_y_flip = 0x40;
constexpr uint8_t attr_x_flip = 0x20;
constexpr uint8_t attr_palette = 0x10;

constexpr uint8_t lcdc_obj_enable = 0x02;
constexpr uint8_t lcdc_obj_size = 0x04;
constexpr uint8_t stat_lyc_flag = 0x04;
constexpr uint8_t stat_lyc_interrupt_enable = 0x40;

constexpr uint8_t interrupt_vblank = 0x01;
constexpr uint8_t interrupt_stat = 0x02;

constexpr int mode3_start_dot = 80;

struct Sprite {
  int x = 0;
  int row = 0;
  int tile = 0;
  uint8_t attributes = 0;
};

struct SpriteSelection {
  std::array<Sprite, max_sprites_per_line> sprites{};
  int count = 0;
};

constexpr auto select_sprites(definitions::GameBoyState& state, int scanline,
                              int sprite_height) -> SpriteSelection {
  SpriteSelection selection{};

  for (auto i = 0; i < oam_entry_count; ++i) {
    if (selection.count == max_sprites_per_line) {
      break;
    }

    auto entry = oam_base + i * 4;
    int oam_y = utils::read_memory(state, entry + 0);
    int oam_x = utils::read_memory(state, entry + 1);
    int tile = utils::read_memory(state, entry + 2);
    auto attributes =
        static_cast<uint8_t>(utils::read_memory(state, entry + 3));

    auto top = oam_y - 16;
    auto row = scanline - top;
    if (row < 0 || row >= sprite_height) {
      continue;
    }

    if ((attributes & attr_y_flip) != 0) {
      row = sprite_height - 1 - row;
    }

    if (sprite_height == 16) {
      tile &= 0xFE;
    }

    auto slot = selection.count;
    while (slot > 0 && selection.sprites[slot - 1].x > oam_x - 8) {
      selection.sprites[slot] = selection.sprites[slot - 1];
      --slot;
    }
    selection.sprites[slot] = Sprite{oam_x - 8, row, tile, attributes};
    ++selection.count;
  }

  return selection;
}

constexpr auto sprite_color_id(definitions::GameBoyState& state,
                               const Sprite& sprite, int x) -> int {
  auto column = x - sprite.x;
  if ((sprite.attributes & attr_x_flip) != 0) {
    column = 7 - column;
  }

  auto address = obj_tile_base + sprite.tile * 16 + sprite.row * 2;
  auto low_byte = utils::read_memory(state, address);
  auto high_byte = utils::read_memory(state, address + 1);

  auto bit_index = 7 - column;
  return ((high_byte >> bit_index) & 1) << 1 | ((low_byte >> bit_index) & 1);
}

}  // namespace ppu_detail

constexpr auto update_lyc(definitions::GameBoyState& state) -> void {
  auto lyc = state.io[definitions::io_lyc_addr];
  if (state.ly == lyc) {
    state.io[definitions::io_stat] = static_cast<uint8_t>(
        state.io[definitions::io_stat] | ppu_detail::stat_lyc_flag);
    if ((state.io[definitions::io_stat] &
         ppu_detail::stat_lyc_interrupt_enable) != 0) {
      state.io[definitions::io_vblank_interrupt_addr] =
          static_cast<uint8_t>(state.io[definitions::io_vblank_interrupt_addr] |
                               ppu_detail::interrupt_stat);
    }
  } else {
    state.io[definitions::io_stat] = static_cast<uint8_t>(
        state.io[definitions::io_stat] & ~ppu_detail::stat_lyc_flag);
  }
}

constexpr auto render_scanline(
    definitions::GameBoyState& state,
    std::array<uint8_t, definitions::display_size>& framebuffer) -> void {
  auto scanline = static_cast<int>(state.ly);
  auto lcdc = utils::read_memory(state, definitions::lcdc_address);
  auto lcdc_flags = utils::get_lcd_control_flags(lcdc);
  auto bgp = utils::read_memory(state, definitions::bgp_address);
  auto obp0 = utils::read_memory(state, ppu_detail::obp0_address);
  auto obp1 = utils::read_memory(state, ppu_detail::obp1_address);
  auto scy =
      static_cast<int>(utils::read_memory(state, definitions::scy_address));
  auto scx =
      static_cast<int>(utils::read_memory(state, definitions::scx_address));
  auto wy =
      static_cast<int>(utils::read_memory(state, definitions::wy_address));
  auto wx =
      static_cast<int>(utils::read_memory(state, definitions::wx_address));

  auto obj_enable = (lcdc & ppu_detail::lcdc_obj_enable) != 0;
  auto sprite_height = (lcdc & ppu_detail::lcdc_obj_size) != 0 ? 16 : 8;

  auto tile_base_addr = lcdc_flags.bg_tile_map ? 0x9C00 : 0x9800;
  auto win_tile_base_addr = lcdc_flags.window_tile_map ? 0x9C00 : 0x9800;

  std::array<uint8_t, definitions::display_width> bg_color_ids{};
  auto window_drawn_on_line = false;

  for (auto x = 0; x < definitions::display_width; ++x) {
    auto color_id = 0;
    auto shade = 0;

    if (lcdc_flags.bg_and_window_enable) {
      auto in_window =
          lcdc_flags.window_enable && scanline >= wy && x >= (wx - 7);

      auto map_addr = 0;
      auto pixel_x_in_tile = 0;
      auto pixel_y_in_tile = 0;

      if (in_window) {
        auto win_y = static_cast<int>(state.window_line_counter);
        auto win_x = x - (wx - 7);
        auto tile_col = win_x / 8;
        auto tile_row = win_y / 8;
        pixel_x_in_tile = win_x % 8;
        pixel_y_in_tile = win_y % 8;
        map_addr = win_tile_base_addr + tile_row * 32 + tile_col;
        window_drawn_on_line = true;
      } else {
        auto bg_y = (scy + scanline) % definitions::bg_height;
        auto bg_x = (scx + x) % definitions::bg_width;
        auto tile_col = bg_x / 8;
        auto tile_row = bg_y / 8;
        pixel_x_in_tile = bg_x % 8;
        pixel_y_in_tile = bg_y % 8;
        map_addr = tile_base_addr + tile_row * 32 + tile_col;
      }

      auto tile_index = utils::read_memory(state, map_addr);
      auto tile_data_addr = 0;
      if (lcdc_flags.bg_and_window_tiles) {
        tile_data_addr = 0x8000 + tile_index * 16;
      } else {
        tile_data_addr = 0x9000 + static_cast<int8_t>(tile_index) * 16;
      }

      auto low_byte =
          utils::read_memory(state, tile_data_addr + pixel_y_in_tile * 2);
      auto high_byte =
          utils::read_memory(state, tile_data_addr + pixel_y_in_tile * 2 + 1);

      auto bit_index = 7 - pixel_x_in_tile;
      color_id =
          ((high_byte >> bit_index) & 1) << 1 | ((low_byte >> bit_index) & 1);
      shade = (bgp >> (color_id * 2)) & 0b11;
    }

    bg_color_ids[x] = static_cast<uint8_t>(color_id);
    framebuffer[scanline * definitions::display_width + x] =
        static_cast<uint8_t>(shade);
  }

  if (obj_enable) {
    auto selection = ppu_detail::select_sprites(state, scanline, sprite_height);

    for (auto x = 0; x < definitions::display_width; ++x) {
      for (auto i = 0; i < selection.count; ++i) {
        const auto& sprite = selection.sprites[i];
        if (x < sprite.x || x >= sprite.x + 8) {
          continue;
        }

        auto color_id = ppu_detail::sprite_color_id(state, sprite, x);
        if (color_id == 0) {
          continue;
        }

        if ((sprite.attributes & ppu_detail::attr_bg_priority) != 0 &&
            bg_color_ids[x] != 0) {
          break;
        }

        auto palette =
            (sprite.attributes & ppu_detail::attr_palette) != 0 ? obp1 : obp0;
        framebuffer[scanline * definitions::display_width + x] =
            static_cast<uint8_t>((palette >> (color_id * 2)) & 0b11);
        break;
      }
    }
  }

  if (window_drawn_on_line) {
    state.window_line_counter++;
  }
}

constexpr auto step_ppu(
    definitions::GameBoyState& state, uint8_t cycles,
    std::array<uint8_t, definitions::display_size>& framebuffer) -> bool {
  auto frame_ready = false;
  auto before = state.ppu_cycles;
  state.ppu_cycles += cycles;

  if (state.ly < definitions::display_height &&
      before < ppu_detail::mode3_start_dot &&
      state.ppu_cycles >= ppu_detail::mode3_start_dot) {
    render_scanline(state, framebuffer);
  }

  if (state.ppu_cycles >= definitions::num_dots_per_scanline) {
    state.ppu_cycles -= definitions::num_dots_per_scanline;
    state.ly++;

    if (state.ly >= definitions::num_scanlines_per_frame) {
      state.ly = 0;
      state.window_line_counter = 0;
    }

    if (state.ly == definitions::display_height) {
      state.io[definitions::io_vblank_interrupt_addr] =
          static_cast<uint8_t>(state.io[definitions::io_vblank_interrupt_addr] |
                               ppu_detail::interrupt_vblank);
      frame_ready = true;
    }

    update_lyc(state);
  }

  return frame_ready;
}

}  // namespace gbdmg

#endif
