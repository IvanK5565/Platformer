#pragma once

namespace myGame {
  class Texture;

  class Window {
    SDL_Window* window;
    TTF_Font* font;
    Texture loadingTexture;
    bool error;
  public:
    SDL_Renderer* renderer;
    Window();

    int init(int, int, std::string);
    Texture* loadTexture(std::string path);
    Texture* loadTexture(const char *path);
  };
}