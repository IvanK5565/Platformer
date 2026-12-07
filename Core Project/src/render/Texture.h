#pragma once
#include <string>
#include "ErrorLog.h"
#include "SDL.h"
#include "SDL_Image.h"

namespace myGame {
  class Texture {
    SDL_Texture* rowTexture;

  public:
    Texture() {

    }

    Texture(SDL_Renderer *renderer, const char *path): Texture(renderer, std::string(path)) {}
      
      Texture(SDL_Renderer *renderer, const string &path) {
      SDL_Texture* newTexture = nullptr;
      SDL_Surface* loadedSurface = IMG_Load(path.c_str());
      if (loadedSurface == NULL) {
        std::string error = "Unable to load image " + path + "!SDL_image Error : " + IMG_GetError() + "\n";
        printf(error.c_str());
        setError(error);
        throw(error.c_str());
      }

      newTexture = SDL_CreateTextureFromSurface(renderer, loadedSurface);
      if (newTexture == NULL)
      {
        std::string error = "Unable to load image " + path + "!SDL_image Error : " + SDL_GetError() + "\n";
        printf(error.c_str());
        setError(error);throw(error.c_str());
      }
      //Get rid of old loaded surface
      SDL_FreeSurface(loadedSurface);
      rowTexture = newTexture;
    }

    Texture(SDL_Renderer *renderer, SDL_Surface *surface) {
      if (surface == NULL)
      {
        throw("Unable to render null surface!");
      }
      // Create texture from surface pixels
      rowTexture = SDL_CreateTextureFromSurface(renderer, surface);
      if (rowTexture == NULL)
      {
        std::string error = "Unable to create texture from rendered text! SDL Error: ";
        error.append(SDL_GetError());
        throw(error.c_str());
      }
    }

    ~Texture() {
      if (rowTexture != NULL && rowTexture != nullptr) {
        SDL_DestroyTexture(rowTexture);
        rowTexture = nullptr;
      }
    }

    SDL_Texture *getRow() {
      return rowTexture;
    }
  };
}