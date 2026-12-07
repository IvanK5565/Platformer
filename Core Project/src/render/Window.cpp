#include "SDL.h";
#include "SDL_Image.h";
#include "SDL_ttf.h";
#include "ErrorLog.h"
#include "Window.h";
#include "Texture.h";

namespace myGame {
  Window::Window(): error{false} {
    loadingTexture = Texture();
  }

  Window::~Window() {
		//Free global font
		if (font != nullptr)
			TTF_CloseFont(font);
		font = NULL;

		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);

		TTF_Quit();
		IMG_Quit();
		SDL_Quit();
  }

  int Window::init(int width, int height, std::string fontPath) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
      printf("SDL could not initialize! SDL Error: %s\n", SDL_GetError());
      error = true;
    }
    window = SDL_CreateWindow("SDL Tutorial", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_BORDERLESS);
    if (window == NULL)
    {
      printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
      error = true;
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL)
    {
      printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());
      error = true;
    }
    int imgFlags = IMG_INIT_PNG;
    if (!(IMG_Init(imgFlags) & imgFlags))
    {
      printf("SDL_image could not initialize! SDL_image Error: %s\n", IMG_GetError());
      error = true;
    }
    // Initialize SDL_ttf and font
    if (TTF_Init() == -1)
    {
      printf("SDL_ttf could not initialize! SDL_ttf Error: %s\n", TTF_GetError());
      error = true;
    }
    font = TTF_OpenFont(fontPath.c_str(), 28);
    if (font == NULL)
    {
      printf("Failed to load font! SDL_ttf Error: %s\n", TTF_GetError());
      error = true;
    }

    // Create loading screen
    SDL_Surface* textSurface = TTF_RenderText_Solid(font, "***LOADING***", { 0,0,0 });
    try
    {
      // Create texture from surface pixels
      loadingTexture = Texture(renderer, textSurface);
    }
    catch(const std::exception& e)
    {
      printf("%s\n", e.what());
      auto ttf_error = TTF_GetError();
      if (ttf_error) {
        printf("%s\n", ttf_error);
      }
      error = true;
    }

    //Get rid of old surface
    SDL_FreeSurface(textSurface);
    return 0;
  }

  Texture *Window::loadTexture(std::string path)
  {
    return new Texture(renderer, path);
  }

  Texture *Window::loadTexture(const char *path)
  {
    return new Texture(renderer, path);
  }
}