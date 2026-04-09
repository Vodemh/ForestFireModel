#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "probability.h"
#include "Drossel-Schwabl_simulation.h"

#define MIN_CLUSTER_SIZE 5 // Ігноруємо кластери <=5 дерев
#define LARGE_FIRE_THRESHOLD 0.10 // 10% від усіх дерев


static void dfs(int *grid, int N, int x, int y,
                int *visited, int *size) {

    if (x < 0 || x >= N || y < 0 || y >= N)
        return;

    int idx = x*N + y;

    if (visited[idx] || grid[idx] != TREE)
        return;

    visited[idx] = 1;
    (*size)++;

    dfs(grid, N, x+1, y, visited, size);
    dfs(grid, N, x-1, y, visited, size);
    dfs(grid, N, x, y+1, visited, size);
    dfs(grid, N, x, y-1, visited, size);
}


// Повертає середній розмір кластера (>5 дерев)
// Через вказівник повертає ризик великої пожежі
double compute_forest_statistics(int *grid, int N,
                                 double *fire_risk) {

    int *visited = calloc(N*N, sizeof(int));
    if (!visited) {
        *fire_risk = 0.0;
        return 0.0;
    }

    int total_trees = 0;
    int max_cluster_size = 0;

    int filtered_cluster_sum = 0;    // сума розмірів кластерів >5
    int filtered_cluster_count = 0;  // кількість кластерів >5

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            int idx = i*N + j;

            if (!visited[idx] && grid[idx] == TREE) {

                int size = 0;
                dfs(grid, N, i, j, visited, &size);

                total_trees += size;

                if (size > max_cluster_size)
                    max_cluster_size = size;

                // Ігноруємо дрібні кластери
                if (size > MIN_CLUSTER_SIZE) {
                    filtered_cluster_sum += size;
                    filtered_cluster_count++;
                }
            }
        }
    }

    free(visited);

    if (total_trees == 0) {
        *fire_risk = 0.0;
        return 0.0;
    }

    // Середній розмір кластера
    double avg_cluster = 0.0;

    if (filtered_cluster_count > 0)
        avg_cluster = (double)filtered_cluster_sum /
                      filtered_cluster_count;

    // Ризик великої пожежі >10% території
    double largest_ratio =
        (double)max_cluster_size / total_trees;

    double risk =
        (largest_ratio / LARGE_FIRE_THRESHOLD) * 100.0;

    if (risk > 100.0)
        risk = 100.0;

    *fire_risk = risk;

    return avg_cluster;
}

