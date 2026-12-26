#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 500
#define CELL_WIDTH 10
#define CELL_HEIGHT 10


int main(){
	
	char *title = "Conway's Game of Life";
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0){
		printf("Error initializing SDL: %s\n", SDL_GetError());
	}
	int start_x = WINDOW_WIDTH / 2;
	int start_y = WINDOW_HEIGHT / 2;
	Uint32 white = 0xffffff;

	SDL_Window* win = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	SDL_Rect rect = {start_x, start_y, CELL_WIDTH, CELL_HEIGHT};
	SDL_Surface* window_surface = SDL_GetWindowSurface(win);
	SDL_FillRect(window_surface, &rect, white);
	SDL_UpdateWindowSurfaceRects(win, &rect, 1);

	SDL_Delay(5000);

	return 0;
}
