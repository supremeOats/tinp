#include "game.h"

void Game::loop()
{
	if (!engine.init())
		throw std::runtime_error("Problem with SDL Renderer");

	Input userInput = take_input();

	while (userInput != Input::EXIT || game_won())
	{
		engine.update();
	}

	engine.exit();
}
