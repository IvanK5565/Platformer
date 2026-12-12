#pragma once
#include "Collide.h"
#include <SDL.h>
#include <string>
#include <vector>

namespace myGame {
	class MapData {
	public:
		int width, height;
		std::vector<std::vector<int>> tileNums;
		CollidesList walls;
		std::vector<SDL_Point> enemies;
		SDL_Point player;
		Rectangle winZone;
		bool loaded;

		MapData();
		void loadLevel(const std::string);
		size_t enemyCount();
	};
}
