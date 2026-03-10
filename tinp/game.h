#pragma once
#include <string>
#include "entities.hpp"

class Game
{
public:
	bool run();
	void stop();
	void loop();

private:
	Input take_input();
	bool game_won();

private:
	Game* game;

private:
	Ball ball();
	Block player1, player2;
	Counter c1, c2;
	Renderer engine;
};

enum class Input : SDL_Keycode
{
	START = SDLK_SPACE,
	UP = SDLK_UP,
	DOWN = SDLK_DOWN,
	EXIT = SDLK_ESCAPE
};
