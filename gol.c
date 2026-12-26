#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 500
#define CELL_WIDTH 10

#define ROWS (WINDOW_WIDTH / CELL_WIDTH)
#define COLS (WINDOW_HEIGHT / CELL_WIDTH)
#define BORDER_WIDTH 2
#define BORDER_HEIGHT 2
#define WHITE 0xffffff

void draw_grid(SDL_Surface* surf){
	
	for (int i = 0; i < ROWS; i++){
		SDL_Rect line_rows = {i*CELL_WIDTH, 0, BORDER_WIDTH, WINDOW_HEIGHT};
		SDL_FillRect(surf, &line_rows, WHITE);
	}

	for (int j = 0; j < COLS; j++){
		SDL_Rect line_cols = {0, j*CELL_WIDTH, WINDOW_WIDTH, BORDER_HEIGHT};
		SDL_FillRect(surf, &line_cols, WHITE);
	}
}	

int main(){
	
	char *title = "Conway's Game of Life";
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0){
		printf("Error initializing SDL: %s\n", SDL_GetError());
	}
	int start_x = WINDOW_WIDTH / 2;
	int start_y = WINDOW_HEIGHT / 2;
	Uint32 white = 0xffffff;

	SDL_Window* win = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	SDL_Rect rect = {start_x, start_y, CELL_WIDTH, CELL_WIDTH};
	SDL_Surface* window_surface = SDL_GetWindowSurface(win);
	SDL_FillRect(window_surface, &rect, white);
	draw_grid(window_surface);
	SDL_UpdateWindowSurface(win);

	SDL_Delay(5000);

	return 0;
}
