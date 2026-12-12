#pragma once
#include "Drawable.h"
#include "Entity.h"
#include "../entities/Player.h"
#include "Screen.h"
#include "MapData.h"
#include <SDL_Image.h>
#include <string>
#include <vector>
#include <optional>

namespace tinyxml2 {
	class XMLElement;
}
namespace fs = std::filesystem;

namespace myGame {
	class Game;

	class Map : public Screen {
		int curLvl;
		std::vector<SDL_Texture*> tiles;
		EnemyList enemies;
		std::optional<Player> player;
		SDL_Texture* deathScreen;
		SDL_Texture* winScreen;
		SDL_Texture* endGameTexture;
		bool endgame;
		Uint16 alfa;
	public:
		std::string error;
		bool isError;
		Map(Game*, const Data&, SDL_Renderer*);

		virtual ~Map();
		virtual void render(Camera&, SDL_Renderer*) override;
		virtual void act(Uint32) override;
		virtual SDL_Rect getRect() override;
		virtual SDL_Point getFocus() override;
	private:
		bool loadTextures(SDL_Renderer*, const Data&);
		bool createLevel();
		bool nextLevel();
		void restart();
		const MapData& mapData();
	};
}