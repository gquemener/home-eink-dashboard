#pragma once

#include <SDL.h>

namespace dash {

// Enlarges the simulator window. The SDL display keeps drawing at the panel's 800x480 and SDL
// scales the picture to the window (nearest neighbour, so pixels stay sharp); snapshots stay at 800x480.
// The SDL component does not expose its window, but it is the only one this program opens.
inline void zoom_window(int factor, int width, int height) {
  for (uint32_t window_id = 1; window_id <= 16; window_id++) {
    if (SDL_Window *window = SDL_GetWindowFromID(window_id)) {
      SDL_SetWindowSize(window, width * factor, height * factor);
      SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
      return;
    }
  }
}

}  // namespace dash
