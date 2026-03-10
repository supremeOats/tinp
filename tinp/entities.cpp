#include "entities.h"

Ball::Ball(const Vector2D<int> pos, const int color, const int radius, const Vector2D<int> dir, const float speed)
	: Entity(pos, color), radius(radius), velocity(dir), speed(speed) {}

void Ball::render(const Renderer& render) const
{
	//...
}

bool Ball::update(const float dt)
{
	change_position(get_position() + (velocity * dt));
}

void Ball::bounce_horizonatal()
{
	velocity.y *= -1;
}

void Ball::bounce_vertical()
{
	velocity.x *= -1;
}

void Ball::change_velocity(const Vector2D<int> newVelocity)
{
	if (newVelocity == Vector2D<int>{0, 0})
		throw std::invalid_argument("velocity vector cannot be (0,0)");
	
	velocity = newVelocity;
}
