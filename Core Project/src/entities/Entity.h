#pragma once
#include "Drawable.h"
#include "Enums.h"
#include <memory>

namespace myGame {
	using EnemyList = std::vector<std::unique_ptr<Entity>>;

	class Entity : public Drawable {
	protected:
		float x, y;
		float speedY;
		int health, damage;
		Direction lookDir;
		Direction hurtDir;
		//states
		map<States, State*> states;
		States currentState;
		//collides
		const CollidesList& walls;

		Rectangle hitBox;
		Rectangle attackBox;

	public:
		static const int GRAVITY = 600;
		static const int MAXSPEEDY = 200;
		static const int MAXSPEEDX = 200;
		Entity(int, int, int, int, const EntityData&, const CollidesList&, SDL_Renderer*);
		virtual ~Entity();

		float getX() const;
		float getY() const;
		float getSpeedY() const;
		void setSpeedY(float);
		Direction getLookDir();
		Direction getHurtDir();
		bool isDead();
		void setState(States);
		virtual void move(Direction, Uint32);
		void jump();
		void takeDamage(int, Direction);
		virtual void attack() = 0;
		Rectangle& getHitBox();
		bool onGround();
		void collissionUpdate();

		virtual SDL_Rect getRect() override;
		virtual SDL_Point getFocus() override;
		virtual void render(Camera& camera, SDL_Renderer* renderer) override;
	};
}