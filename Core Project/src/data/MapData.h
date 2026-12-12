#pragma once
#include "Entity.h"
#include "../entities/Player.h"
#include <SDL_Image.h>
#include <vector>
#include <memory>

namespace myGame {
	struct MapData {
		int width, height;
		std::vector<std::vector<int>> tileNums;
		CollidesList walls;
		std::vector<SDL_Point> enemies;
		SDL_Point player;
		Rectangle winZone;
		const Data& data;
		bool loaded;

		MapData(const Data&);
		void loadLevel(const int);
		size_t enemyCount();
	};
}