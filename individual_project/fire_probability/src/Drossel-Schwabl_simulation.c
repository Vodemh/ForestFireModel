#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Drossel-Schwabl_simulation.h"

static double rand_double() {
    return rand() / (double)RAND_MAX;
}

void init_grid_from_file(int *grid, int N, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Не вдалося відкрити %s\n", filename);
        exit(1);
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (fscanf(file, "%d", &grid[i*N + j]) != 1) {
                fprintf(stderr, "Помилка читання %s\n", filename);
                fclose(file);
                exit(1);
            }
        }
    }

    fclose(file);
    srand(time(NULL));
}


static int has_burning_neighbor(int *grid, int N, int x, int y) {

    if (x > 0     && grid[(x-1)*N + y] == FIRE) return 1;
    if (x < N-1   && grid[(x+1)*N + y] == FIRE) return 1;
    if (y > 0     && grid[x*N + (y-1)] == FIRE) return 1;
    if (y < N-1   && grid[x*N + (y+1)] == FIRE) return 1;

    return 0;
}


void step_simulation(int *grid, int *new_grid, int N, double p, double f) {

    int fire_present = 0;

    for (int i = 0; i < N*N; i++) {
        if (grid[i] == FIRE) {
            fire_present = 1;
            break;
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            int idx = i*N + j;

            if (grid[idx] == EMPTY) {

                if (!fire_present && rand_double() < p)
                    new_grid[idx] = TREE;
                else
                    new_grid[idx] = EMPTY;
            }

            else if (grid[idx] == TREE) {

                if (has_burning_neighbor(grid, N, i, j))
                    new_grid[idx] = FIRE;

                else if (!fire_present && rand_double() < f)
                    new_grid[idx] = FIRE;

                else
                    new_grid[idx] = TREE;
            }

            else if (grid[idx] == FIRE) {
                new_grid[idx] = EMPTY;
            }
        }
    }

    for (int i = 0; i < N*N; i++)
        grid[i] = new_grid[i];
}
