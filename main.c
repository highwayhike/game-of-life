#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>



#define WIDTH 16
#define HEIGHT 16


typedef enum {
    ALIVE = '#',
    DEAD = '-'
} State;

typedef struct {
    State state;    // Alive or dead 
} Cell;

Cell grid[WIDTH][HEIGHT];

void _init_grid();
int print_grid();
void populate_grid();
int count_neighbours();

void _init_grid(){
    for (size_t i = 0; i < HEIGHT; i++){
        for (size_t j = 0; j < WIDTH; j++){
            grid[i][j].state = DEAD;
        }
    }
}

int print_grid(){
	int alive_count = 0;
	for (size_t i = 0; i < HEIGHT; i++){
		for (size_t j = 0; j < WIDTH; j++){
			if (grid[i][j].state == ALIVE){
				alive_count++;
			}	
			printf("%c", grid[i][j].state);
		}
		printf("\n");
	}

	return alive_count;
}

void populate_grid(){
	// Generating starting patterns
	grid[HEIGHT/2][WIDTH/2].state = ALIVE;
	grid[HEIGHT/2][(WIDTH/2) + 1].state = ALIVE;
	grid[HEIGHT/2][(WIDTH/2) - 1].state = ALIVE;	
}

int main(int argc, char *argv[]){
	State state;
	Cell cell;
	_init_grid();
	populate_grid();

	while (print_grid() != 0){
		sleep(1);	// Sleep one second => one generation is one second
		system("clear");
	}

	return 0;
}

