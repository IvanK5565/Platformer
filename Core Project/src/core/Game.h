#pragma once
#include "Camera.h"
#include "Data.h"
#include <SDL_ttf.h>
#include <string>

using std::string;

namespace myGame {

	class Screen;
	class Window;
	class Texture;

	class Game {
	private:
		const string fontPath = "./assets/fonts/monogram.ttf";
		Window* window;
		Texture* background = nullptr;
		Camera camera;
		Screen* screen;
		Data data;
		Game();
	public:
		const int SCREEN_WIDTH, SCREEN_HEIGHT;
		const int GAME_WIDTH, GAME_HEIGHT;
		const int CAMERA_WIDTH, CAMERA_HEIGHT;
		bool _quit;
		Game(int, int);
		void loadMainMenu();
		void setNewScreen(Screen* scr);
		void act(Uint32 delay);
		void handleEvent(SDL_Event& e);
		void render();
		int quit();
	};
}
