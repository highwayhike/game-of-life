#include <stdio.h>
#include <stdlib.h>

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
void print_grid();


void _init_grid(){
    for (size_t i = 0; i < WIDTH; i++){
        for (size_t j = 0; j < HEIGHT; j++){
            grid[i][j].state = DEAD;
        }
    }
}

void print_grid(){
    for (size_t i = 0; i < WIDTH; i++){
        for (size_t j = 0; j < HEIGHT; j++){
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }

}

int main(int argc, char *argv[]){

    int option;
    printf("Enter starting pattern:\n1. R-pentomino, 2. Acorn, 3. Gosper glider gun\n> ");
    scanf("%d", &option);

    _init_grid();
    print_grid();

    

    return 0;
}