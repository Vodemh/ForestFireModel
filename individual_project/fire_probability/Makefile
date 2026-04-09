CC = gcc
CFLAGS = -Wall -O3
INCLUDE = include

SRC_GRID = src/image_to_grid.c
SRC_SIM  = src/Drossel-Schwabl_simulation.c
SRC_PROB = src/probability.c
SRC_VIS  = src/visualization.c

OUT_DIR  = build
DATA_DIR = data

OUT_GRID = $(OUT_DIR)/image_to_grid
OUT_VIS  = $(OUT_DIR)/visualization

SDL_FLAGS = `sdl2-config --cflags`
SDL_LIBS  = `sdl2-config --libs`
TTF_LIBS  = -lSDL2_ttf

LIBS = $(SDL_LIBS) $(TTF_LIBS) -lm


all: run


$(OUT_DIR):
	mkdir -p $(OUT_DIR)


$(OUT_GRID): $(SRC_GRID) | $(OUT_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE) $< -o $@ -lm


$(OUT_VIS): $(SRC_VIS) $(SRC_SIM) $(SRC_PROB) | $(OUT_DIR)
	$(CC) $(CFLAGS) -I$(INCLUDE) $(SDL_FLAGS) \
	$(SRC_VIS) $(SRC_SIM) $(SRC_PROB) \
	-o $@ $(LIBS)


generate: $(OUT_GRID)
	@echo ">>> Генеруємо grid.txt..."
	./$(OUT_GRID)


run: generate $(OUT_VIS)
	@echo ">>> Запуск симуляції..."
	./$(OUT_VIS)


clean:
	rm -rf $(OUT_DIR)
	rm -f $(DATA_DIR)/grid.txt
