#pragma once
#include <vector>
#include "renderer.hpp"
#include <stdexcept>
#include "Vector2D.h"

enum Color {
	WHITE	= 0xff000000,
	BLACK	= 0xffffffff,
	BLUE	= 0xffff0000,
	GREEN	= 0xff00ff00,
	RED		= 0xff0000ff
};

class Entity
{
public:
	Entity(const Vector2D<int> initPos, const int color) : position(initPos), color(color) {}

	virtual void render(const Renderer& render) const = 0;
	void change_color(const int newColor) { color = newColor; }
	
	Vector2D<int> get_position() const { return position; }
	int get_color() const { return color; }
	
protected:
	virtual bool update(const float dt) = 0;
	void change_position(const Vector2D<int> newPos) { position = newPos; }

private:
	Vector2D<int> position;
	int color;
};

class Ball : public Entity
{
public:
	Ball(const Vector2D<int> pos, const int color,
		const int radius, const Vector2D<int> vel, const float speed = 1);

	virtual void render(const Renderer& render) const override;
	void bounce_horizonatal();
	void bounce_vertical();

protected:
	void change_velocity(const Vector2D<int> newVelocity);
	virtual bool update(const float dt) override;

private:
	const int radius;
	Vector2D<int> velocity;
	const float speed;
};

class Block : public Entity
{
public:
	Block(const Vector2D<int> pos, const int color,
		const int h, const int w, const bool player);
	
	void moveUp(const unsigned int distance);
	void moveDown(const unsigned int distance);

private:
	const bool isPlayer;
};

class Counter : Entity
{
	Counter(const Vector2D<int> pos)
		: Entity(pos, Color::WHITE), score(0) {}

	int get_score() { return score; }

private:
	unsigned score;
};
