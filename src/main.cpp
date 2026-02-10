#include <SDL3/SDL.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <iostream>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>

#include "chip8.h"

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static Chip8 chip;
static SDL_Texture *screen = NULL;

#define WINDOW_WIDTH 64
#define WINDOW_HEIGHT 32

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
	if (!chip.load_program("/home/caduardo/code/chip8/games/octojam2title.ch8")) {
        SDL_Log("Couldn't load program");
		return SDL_APP_FAILURE;
	}

    SDL_SetAppMetadata("Example Renderer Clear", "1.0", "com.example.renderer-clear");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("examples/renderer/clear", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!screen) {
		SDL_Log("Couldn't create streaming texture: %s", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	SDL_SetTextureScaleMode(screen, SDL_SCALEMODE_NEAREST);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{

	const Uint64 now = SDL_GetTicks();


	if (now % 16 == 0) {
		chip.DT -= (chip.DT == 0) ? 0 : 1;
		chip.ST -= (chip.ST == 0) ? 0 : 1;
	} else 
		return SDL_APP_CONTINUE;



	SDL_FRect dst_rect;

	chip.run_op(0);

	//if (now % 16 != 0) {
		//return SDL_APP_CONTINUE;
	//}

	pixel* pixels = NULL;
	int pitch;


	if (SDL_LockTexture(screen, NULL, (void**)&pixels, &pitch)) {

		SDL_memset4(pixels, 0xC03000FF, (32*pitch)/sizeof(pixel));

		chip.update_pixels(pixels);

		SDL_UnlockTexture(screen);
	}

	SDL_SetRenderDrawColor(renderer, 100, 100, 100, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);

	dst_rect.x = 0;
	dst_rect.y = 0;
	dst_rect.w = (float) (WINDOW_WIDTH);
	dst_rect.h = (float) (WINDOW_HEIGHT);

	SDL_RenderTexture(renderer, screen, NULL, &dst_rect);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
}
