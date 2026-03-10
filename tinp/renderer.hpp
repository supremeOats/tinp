#pragma once
#include <SDL.h>

class Renderer
{
public:
	bool init(const char* WINDOW_TITLE = "TINP");
	void exit();
	void update();
	void render();

	uint16_t w_heigth() const { return WINDOW_HEIGHT; }
	uint16_t w_width() const { return WINDOW_WIDTH; }

private:
	Renderer(const uint16_t W_HEIGHT, const uint16_t W_WIDTH, const char* W_TITLE = "SDL3 Window");
	~Renderer();

private:
	Renderer* instance;

	SDL_Window* gSDLWindow;
	SDL_Renderer* gSDLRenderer;
	SDL_Texture* gSDLTexture;

	uint32_t* gFrameBuffer;

	bool gDone;

	const uint16_t WINDOW_WIDTH;
	const uint16_t WINDOW_HEIGHT;
};