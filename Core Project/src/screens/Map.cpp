#include "Map.h"
#include "Game.h"
#include "MainMenu.h"
#include "TextureLoader.h"
#include "StringUtils.h"
#include "Enemy.h"
#include "tinyxml2.h"
#include <algorithm>

namespace myGame {
	Map::Map(Game *game, const Data& data, SDL_Renderer* renderer)
		: Screen(game, data, renderer), tiles{}, curLvl(0), endgame{ false }, alfa{ 0 } {
		loadTextures(renderer, data);
		createLevel();
	}
	Map::~Map() {
		// TODO: remove raw sdl
		for (size_t i = 0; i < tiles.size(); i++)
		{
			SDL_DestroyTexture(tiles[i]);
		}
		enemies.clear();
		SDL_DestroyTexture(deathScreen);
		SDL_DestroyTexture(winScreen);
		player.reset();
	}

	void Map::render(Camera& camera, SDL_Renderer* renderer) {
		SDL_Rect pos = { 0,0,32,32 };
		const auto& tileNums = mapData().tileNums;
		for (size_t i = 0; i < mapData().height; i++)
		{
			for (size_t j = 0; j < mapData().width; j++)
			{
				if (tileNums[i][j] < 0) {
					continue;
				}
				pos.x = j * pos.w;
				pos.y = i * pos.h;
				if (SDL_HasIntersection(&pos, &camera.rect) == SDL_TRUE) {
					pos.x -= camera.rect.x;
					pos.y -= camera.rect.y;
					SDL_RenderCopy(renderer, tiles[tileNums[i][j]], NULL, &pos);
				}
			}
		}

#ifdef DEBUG
		for (Collide* hitBox : walls)
		{
			hitBox->drawBorder(renderer, camera);
		}
#endif // DEBUG

		player->render(camera, renderer);

		for (const auto& enemy : enemies) {
			enemy->render(camera, renderer);
		}

		pos = { camera.rect.w / 2 - 330 / 2, camera.rect.h / 2 - 70 / 2, 330,70 };

		if (endgame) {
			SDL_SetTextureAlphaMod(endGameTexture, alfa);
			SDL_RenderCopy(renderer, endGameTexture, NULL, &pos);
		}
	}

	void Map::act(Uint32 delay)
	{
		const Uint8* currentKeyStates = SDL_GetKeyboardState(NULL);

		if (currentKeyStates[SDL_SCANCODE_ESCAPE])
		{
			game->setNewScreen(new MainMenu(game, data, renderer));
			return;
		}
		player->act(delay);
		int enemiesAlive= 0;
		for (const auto& enemy : enemies) {
			enemy->act(delay);
			if (!enemy->isDead()) {
				enemiesAlive++;
			}
		}
		if (endgame) {
			alfa += delay * 32 / 125;
			if (alfa > 255) {
				game->setNewScreen(new MainMenu(game, data, renderer));
			}
			return;
		}
		if (player->isDead()) {
			endgame = true;
			endGameTexture = deathScreen;
		}
		else if (player->getHitBox().checkCollision(mapData().winZone) && enemiesAlive == 0) {
			//WIN
			if (nextLevel()) {
				endgame = true;
				endGameTexture = winScreen;
			}
		}
	}

	SDL_Rect Map::getRect()
	{
		return SDL_Rect{ 0,0, mapData().width * 32, mapData().height * 32 };
	}
	SDL_Point Map::getFocus()
	{
		return player->getFocus();
	}

	bool Map::loadTextures(SDL_Renderer* renderer, const Data& data) {
		string folder = data.tiles.place;
		for (int i = 0; i < data.tiles.count; i++) {
			string nameFile = "";
			if (i < 10) nameFile = "0";
			nameFile += std::to_string(i) + "." + data.tiles.type;

			SDL_Texture* newTexture = loadTexture(renderer, folder + nameFile);
			if (newTexture == NULL) return false;
			tiles.push_back(newTexture);
		}
		deathScreen = loadTexture(renderer, data.maps.deadPath);
		winScreen = loadTexture(renderer, data.maps.winPath);
		SDL_SetTextureBlendMode(deathScreen, SDL_BLENDMODE_BLEND);
		SDL_SetTextureBlendMode(winScreen, SDL_BLENDMODE_BLEND);

#ifdef DEBUG
		for (const auto& entry : fs::directory_iterator(folder)) {
			std::cout << entry.path() << std::endl;
		}
#endif // DEBUG
		return true;
	}

	bool Map::createLevel()
	{
		enemies.clear();

		int x = mapData().player.x;
		int y = mapData().player.y;
		player.emplace(x, y, data.player, mapData().walls, enemies, renderer);

		for (auto enemy : mapData().enemies) {
			enemies.push_back(std::make_unique<Enemy>(enemy.x, enemy.y, data.bandit[rand() % 2], mapData().walls, &*player, renderer));
		}
		return true;
	}
	
	bool Map::nextLevel()
	{
		if (curLvl + 1 >= data.levels.size()) {
			//game->setNewScreen(new MainMenu(game, data, renderer));
			return true;
		}

		++curLvl;
		createLevel();
		return false;
	}
	void Map::restart()
	{
		curLvl = 0;
		createLevel();
	}

	const MapData& Map::mapData()
	{
		return data.levels[curLvl];
	}
}