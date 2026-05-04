#include "sdl.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>
#include <utility>
#include <vector>

#include "definitions.hpp"

std::expected<sdl::Host, std::string> sdl::init_host() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    return std::unexpected(SDL_GetError());
  }
  auto host = Host{};
  if (!SDL_CreateWindowAndRenderer("GameBoy Emulator",
                                   gbdmg::definitions::display_width * scale,
                                   gbdmg::definitions::display_height * scale,
                                   0, &host.window, &host.renderer)) {
    return std::unexpected(SDL_GetError());
  }

  // Nearest neighbor scaling
  SDL_SetRenderLogicalPresentation(host.renderer,
                                   gbdmg::definitions::display_width,
                                   gbdmg::definitions::display_height,
                                   SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

  host.texture = SDL_CreateTexture(
      host.renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
      gbdmg::definitions::display_width, gbdmg::definitions::display_height);

  SDL_SetTextureScaleMode(host.texture, SDL_ScaleMode::SDL_SCALEMODE_NEAREST);

  return host;
}

void sdl::shutdown_host(Host& host) {
  if (host.texture) {
    SDL_DestroyTexture(host.texture);
    host.texture = nullptr;
  }
  if (host.renderer) {
    SDL_DestroyRenderer(host.renderer);
    host.renderer = nullptr;
  }
  if (host.window) {
    SDL_DestroyWindow(host.window);
    host.window = nullptr;
  }
  SDL_Quit();
}

void sdl::render(std::array<uint8_t, gbdmg::definitions::display_size> data,
                 Host& host) {
  std::array<uint32_t, gbdmg::definitions::display_size> pixels{};
  assert(data.size() == gbdmg::definitions::display_size &&
         "input data inconsistent");
  for (size_t i = 0; i < gbdmg::definitions::display_size; ++i) {
    switch (data[i]) {
      case 0x00:
        pixels[i] = 0xFFFFFFFF;  // white
        break;
      case 0x01:
        pixels[i] = 0xFFAAAAAA;  // light gray
        break;
      case 0x02:
        pixels[i] = 0xFF555555;  // dark gray
        break;
      case 0x03:
        pixels[i] = 0xFF000000;  // black
        break;
      default:
        std::unreachable();
    }
  }

  SDL_UpdateTexture(host.texture, nullptr, pixels.data(),
                    gbdmg::definitions::display_width * sizeof(uint32_t));
  SDL_RenderClear(host.renderer);
  SDL_RenderTexture(host.renderer, host.texture, nullptr, nullptr);
  SDL_RenderPresent(host.renderer);
}
