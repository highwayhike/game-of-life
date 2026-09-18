#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>


#define WIDTH (150)
#define HEIGHT (36)


typedef enum {
    ALIVE = 'o',
    DEAD = '-'
} State;

typedef struct {
    State state;    // Alive or dead 
} Cell;

Cell grid[HEIGHT][WIDTH];

void _init_grid();	// Initializes grid full of dead cells at the beginning
int print_grid();	// Prints current grid configuration
void populate_grid();	// Populates grid with the desired starting pattern
void next_generation();	// Changes grid according to game logic, spawns new generation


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
	// Generating random starting patterns
	

	// Blinker pattern
	//grid[HEIGHT/2][WIDTH/2].state = ALIVE;
	//grid[HEIGHT/2][(WIDTH/2) + 1].state = ALIVE;
	//grid[HEIGHT/2][(WIDTH/2) - 1].state = ALIVE;	
	

	// Glider 
	//grid[HEIGHT / 2][WIDTH / 2].state = ALIVE;
	//grid[(HEIGHT / 2) + 1][(WIDTH / 2) + 1].state = ALIVE;
	//grid[(HEIGHT / 2) - 1][(WIDTH / 2) + 2].state = ALIVE;
	//grid[HEIGHT / 2][(WIDTH / 2) + 2].state = ALIVE;
	//grid[(HEIGHT / 2) + 1][(WIDTH / 2) + 2].state = ALIVE;
	

	// Gosper glider gun 
	
	// BLOCK
	grid[HEIGHT / 6][WIDTH].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH].state = ALIVE;	
	grid[HEIGHT / 6][WIDTH + 1].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH + 1].state = ALIVE;	
	
	// GUN PART I
	grid[HEIGHT / 6][WIDTH + 10].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH  + 10].state = ALIVE;	
	grid[HEIGHT / 6 + 2][WIDTH + 10].state = ALIVE;	
	grid[HEIGHT / 6 - 1][WIDTH + 11].state = ALIVE;	
	grid[HEIGHT / 6 + 3][WIDTH + 11].state = ALIVE;	
	grid[HEIGHT / 6 - 2][WIDTH + 12].state = ALIVE;	
	grid[HEIGHT / 6 + 4][WIDTH + 12].state = ALIVE;	
	grid[HEIGHT / 6 - 2][WIDTH + 13].state = ALIVE;	
	grid[HEIGHT / 6 + 4][WIDTH + 13].state = ALIVE;	
	grid[HEIGHT / 6 - 1][WIDTH+ 15].state = ALIVE;	
	grid[HEIGHT / 6][WIDTH + 16].state = ALIVE;	
	grid[HEIGHT / 6 + 3][WIDTH + 15].state = ALIVE;	
	grid[HEIGHT / 6 + 2][WIDTH + 16].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH + 16].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH + 17].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH + 14].state = ALIVE;	

	
	// GUN PART II
	grid[HEIGHT / 6 - 2][WIDTH + 20].state = ALIVE;	
	grid[HEIGHT / 6 - 2][WIDTH + 21].state = ALIVE;	
	grid[HEIGHT / 6 - 1][WIDTH + 20].state = ALIVE;	
	grid[HEIGHT / 6 -1][WIDTH + 21].state = ALIVE;	
	grid[HEIGHT / 6][WIDTH + 20].state = ALIVE;	
	grid[HEIGHT / 6][WIDTH + 21].state = ALIVE;	
	grid[HEIGHT / 6 - 3][WIDTH + 22].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH + 22].state = ALIVE;	
	grid[HEIGHT / 6 + 1][WIDTH + 24].state = ALIVE;	
	grid[HEIGHT / 6 - 3][WIDTH + 24].state = ALIVE;	
	grid[HEIGHT / 6 + 2][WIDTH + 24].state = ALIVE;	
	grid[HEIGHT / 6 - 4][WIDTH + 24].state = ALIVE;	
	
	
	// Block
	grid[HEIGHT / 6 - 2][WIDTH + 34].state = ALIVE;
	grid[HEIGHT / 6 -1][WIDTH + 34].state = ALIVE;
	grid[HEIGHT / 6 - 2][WIDTH+ 35].state = ALIVE;
	grid[HEIGHT / 6 -1][WIDTH + 35].state = ALIVE;
	


}

void next_generation(){
	
	Cell new_grid[HEIGHT][WIDTH];	// Next generation grid
					//
	
	for (short int i = 0; i < HEIGHT; i++){
		for (short int j = 0; j < WIDTH; j++){
			int alive_n = 0;
			for (short int k = -1; k <= 1; k++){
				for (short int l = -1; l <= 1; l++){
					
					if (k == 0 && l == 0) continue;	// Ignore cases where grid[i][j]
					short int n_i, n_j;
					
					n_i = i + k;
					n_j = j + l;

					if (n_i < 0 || n_i >= HEIGHT || n_j < 0 || n_j >= WIDTH) continue;

					if (grid[n_i][n_j].state == ALIVE) alive_n++;

					
			
				}
			}
			
			if (grid[i][j].state == ALIVE){
				if (alive_n == 2 || alive_n == 3) new_grid[i][j].state = ALIVE;
				else new_grid[i][j].state = DEAD;
			}
			else {
				if (alive_n == 3) new_grid[i][j].state = ALIVE;
				else new_grid[i][j].state = DEAD;
			}	
		}
	}
	
	for (short int i = 0; i < HEIGHT; i++){
		for (short int j = 0; j < WIDTH; j++){
			grid[i][j] = new_grid[i][j];
		}
	}	
}

int main(int argc, char *argv[]){
	
	State state;
	Cell cell;
	_init_grid();
	populate_grid();


	int num_generations = 0;

	while (print_grid() != 0){
		sleep(1);	// Sleep one second => one generation is one second
		system("clear");
		printf("Generation: %d\n", num_generations);
		next_generation();
		num_generations++;
	}

	return 0;
}

