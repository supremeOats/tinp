#include "renderer.hpp"
#include <stdexcept>

bool Renderer::init(const char* WINDOW_TITLE)
{
	instance = new Renderer(1080 / 2, 1920 / 2, WINDOW_TITLE);
}

void Renderer::exit()
{
	delete instance;
}

void Renderer::render()
{
	uint8_t* pix;
	int pitch;

	SDL_LockTexture(gSDLTexture, NULL, (void**)&pix, &pitch);

	for (int i = 0, sp = 0, dp = 0; i < WINDOW_HEIGHT; i++, dp += WINDOW_WIDTH, sp += pitch)
		memcpy(pix + sp, gFrameBuffer + dp, WINDOW_WIDTH * 4);

	SDL_UnlockTexture(gSDLTexture);
	SDL_RenderTexture(gSDLRenderer, gSDLTexture, NULL, NULL);
	SDL_RenderPresent(gSDLRenderer);
	SDL_Delay(1);
}

Renderer::Renderer(const uint16_t W_HEIGHT, const uint16_t W_WIDTH, const char* W_TITLE)
	: WINDOW_HEIGHT(W_HEIGHT), WINDOW_WIDTH(W_WIDTH)
{
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
	{
		std::string lastErr = SDL_GetError();
		throw std::runtime_error("Could not init: " + lastErr);
	}

	gFrameBuffer = new (std::nothrow) uint32_t[WINDOW_WIDTH * WINDOW_HEIGHT];
	if (!gFrameBuffer)
	{
		throw std::bad_alloc();
	}

	gSDLWindow = SDL_CreateWindow(W_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE);
	gSDLRenderer = SDL_CreateRenderer(gSDLWindow, NULL);
	gSDLTexture = SDL_CreateTexture(gSDLRenderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

	if (!gSDLWindow || !gSDLRenderer || !gSDLTexture)
	{
		std::string lastErr = SDL_GetError();
		throw std::runtime_error("Could not create: " + lastErr);
	}

	gDone = false;
}

Renderer::~Renderer()
{
	SDL_DestroyTexture(gSDLTexture);
	SDL_DestroyRenderer(gSDLRenderer);
	SDL_DestroyWindow(gSDLWindow);
	SDL_Quit();

	delete[] gFrameBuffer;
}
