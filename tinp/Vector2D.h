#pragma once

template <typename T>
struct Vector2D
{
	T x, y;

	bool operator==(const Vector2D& other) const
	{
		return this->x == other.x && this->y == other.y;
	}

	bool operator!=(const Vector2D& other) const
	{
		return !(*this == other);
	}

	Vector2D& operator*(const float scalar)
	{
		this->x *= scalar;
		this->y *= scalar;
	}

	Vector2D& operator+(const Vector2D& other)
	{
		this->x += other.x;
		this->y += other.y;
	}
};