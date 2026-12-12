#pragma once
#include "Entity.h"

namespace myGame {
	class Player : public Entity {
		const EnemyList& enemies;
	public:
		Player(int x, int y, const EntityData& data, const CollidesList& ground, const EnemyList& enemies, SDL_Renderer* r);
		virtual ~Player();

		virtual void attack() override;
		virtual void act(Uint32 delay) override;
	};
}