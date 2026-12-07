#include "Game.h"
#include "Screen.h"
#include "Texture.h"
#include "MainMenu.h"
#include "Window.h"

namespace myGame {
	Game::Game(int screenWidth, int screenHeight) :
		SCREEN_WIDTH{ screenWidth },
		SCREEN_HEIGHT{ screenHeight },
		GAME_WIDTH{ 1600 < screenWidth ? 1600 : screenWidth },
		GAME_HEIGHT{ 900 < screenHeight ? 900 : screenHeight },
		CAMERA_WIDTH{ 800 },
		CAMERA_HEIGHT{ 480 },
		screen{ nullptr },
		_quit{ false },
		camera(0, 0, 800, 480),
		data{}
	{
		window = new Window();
		window->init(GAME_WIDTH, GAME_HEIGHT, fontPath);
		
		const char* dataPath = "data.xml";
		try
		{
			data.loadFrom(dataPath);
		}
		catch (const std::exception& e)
		{
			fprintf(stderr, "%s\n", e.what());
		}

		try
		{
			background = window->loadTexture(data.backgroundPath);
		}
		catch(const std::exception& e)
		{
			std::cerr << "Background load failed!\n";
			_quit = true;
		}
	}

	void Game::loadMainMenu()
	{
		screen = new MainMenu(this, &data, window->renderer);
	}

	void Game::setNewScreen(Screen* scr)
	{
		if(screen != nullptr) delete screen;
		screen = scr;
	}
	void Game::act(Uint32 delay)
	{
		camera.move(screen->getFocus(), screen->getRect(), delay);
		screen->act(delay);
	}
	void Game::handleEvent(SDL_Event& e)
	{
		if (e.type == SDL_KEYDOWN)
		{
			//Adjust the velocity
			switch (e.key.keysym.sym)
			{
			case SDLK_UP: camera.move(Direction::Up, screen->getRect()); break;
			case SDLK_DOWN: camera.move(Direction::Down, screen->getRect()); break;
			case SDLK_LEFT: camera.move(Direction::Left, screen->getRect()); break;
			case SDLK_RIGHT: camera.move(Direction::Right, screen->getRect()); break;
			}
		}
	}
	void Game::render() {
		SDL_Texture* rawView = SDL_CreateTexture(window->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, camera.rect.w, camera.rect.h);
		if (rawView == NULL)
		{
			printf("Unable to create streamable blank texture! SDL Error: %s\n", SDL_GetError());
		}
		SDL_SetRenderTarget(window->renderer, rawView);
		SDL_SetRenderDrawColor(window->renderer, 0xFF, 0xFF, 0xFF, 0xFF);
		SDL_RenderClear(window->renderer);

		SDL_Rect back = { 0,0,camera.rect.w, camera.rect.h };
		SDL_RenderCopy(window->renderer, background->getRow(), NULL, &back);

		screen->render(camera, window->renderer);

		SDL_Rect pos{
			0,
			0,
			GAME_WIDTH,
			camera.rect.h * (float)GAME_WIDTH / (float)camera.rect.w
		};
		//Clear screen
		SDL_SetRenderTarget(window->renderer, NULL);
		SDL_SetRenderDrawColor(window->renderer, 0xFF, 0xFF, 0xFF, 0xFF);
		SDL_RenderClear(window->renderer);
		SDL_RenderCopy(window->renderer, rawView, NULL, &pos);

		//Update screen
		SDL_RenderPresent(window->renderer);

		SDL_DestroyTexture(rawView);
	}
	int Game::quit() {
		delete screen;
		delete background;
		background = nullptr;

		delete window;

		return _quit ? 1 : 0;
	}
}
