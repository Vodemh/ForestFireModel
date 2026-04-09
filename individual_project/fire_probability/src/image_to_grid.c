#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../include/stb_image.h"

#define N 1000 // розмір сітки для симуляції N*N
#define THRESHOLD 65 // якщо g < 65 то ліс
#define FOREST_DENSITY 0.6 
// початкова густина лісу 60 відсотків, 
// інакше ліс один великий кластер і він одразу згорає, 
// цей параметр можна підібрати знаючи реальну густину лісу

static double rand_double() {
    return rand() / (double)RAND_MAX;
}

int main() {

    srand(time(NULL));

    int width, height, channels;

    unsigned char *img = stbi_load("data/map.png", &width, &height, &channels, 3);

    if (!img) {
        printf("Failed to load image\n");
        return 1;
    }

    printf("Image loaded: %dx%d\n", width, height);

    int **grid = malloc(N * sizeof(int *));
    for (int i = 0; i < N; i++)
        grid[i] = malloc(N * sizeof(int));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {

            // маштабування координат
            int img_y = (i * height) / N;
            int img_x = (j * width)  / N;

            int px = (img_y * width + img_x) * 3; // кожне 3 значення масиву

            int g = img[px + 1];  // зелений канал

            int is_forest_area = (g < THRESHOLD);

            if (is_forest_area && rand_double() < FOREST_DENSITY)
                grid[i][j] = 1;
            else
                grid[i][j] = 0;
        }
    }

    FILE *f = fopen("data/grid.txt", "w");
    if (!f) {
        printf("Failed to create grid.txt\n");
        stbi_image_free(img);
        return 1;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(f, "%d ", grid[i][j]);
        }
        fprintf(f, "\n");
        free(grid[i]);
    }
    free(grid);

    fclose(f);
    stbi_image_free(img);

    printf("grid.txt created successfully\n");

    return 0;
}
