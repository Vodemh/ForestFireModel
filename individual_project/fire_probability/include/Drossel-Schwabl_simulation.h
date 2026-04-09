#ifndef DS_SIMULATION_H
#define DS_SIMULATION_H

#define EMPTY 0
#define TREE  1
#define FIRE  2

// Ініціалізація grid та маски лісу
void init_grid_from_file(int *grid, int N, const char *filename);

// Основна симуляція з циклами
void step_simulation(int *grid, int *new_grid, int N, double p, double f);

#endif
