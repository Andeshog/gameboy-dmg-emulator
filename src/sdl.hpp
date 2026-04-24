#ifndef GB_DMG_EMULATOR_SDL_HPP
#define GB_DMG_EMULATOR_SDL_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

#include <cstdint>
#include <expected>
#include <string>
#include <vector>

namespace sdl {

static constexpr auto scale = 5;  // scale factor for enlarging the display

struct Host {
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  SDL_Texture* texture = nullptr;
};

std::expected<Host, std::string> init_host();
void shutdown_host(Host& host);
void render(std::vector<uint8_t> data, Host& host);

}  // namespace sdl

#endif  // CHIP8_EMULATOR_SDL_HANDLING_HPP
