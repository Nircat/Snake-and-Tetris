CC := gcc
CXX := g++
AR := ar
CFLAGS := -Wall -Wextra -Werror -std=c11 -pedantic
CXXFLAGS := -Wall -Wextra -Werror -std=c++17 -pedantic
CPPFLAGS := -I../../brick_game -I../../brick_game/tetris -I../../brick_game/snake/inc
LDLIBS := -lncurses

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
CHECK_LIBS := -lcheck -lsubunit -lm -pthread -lrt
else
CHECK_LIBS := -lcheck -lm -pthread
endif

BUILD_DIR := build
TETRIS_APP := $(BUILD_DIR)/tetris
SNAKE_APP := $(BUILD_DIR)/snake
TETRIS_TESTS := $(BUILD_DIR)/tetris_tests
SNAKE_TESTS := $(BUILD_DIR)/snake_tests
TETRIS_LIBRARY := $(BUILD_DIR)/libs21_tetris.a

TETRIS_OBJECTS := $(BUILD_DIR)/tetris_object.o $(BUILD_DIR)/tetris_highscore.o
SNAKE_OBJECTS := $(BUILD_DIR)/snake_model.o $(BUILD_DIR)/snake_game_model.o \
	$(BUILD_DIR)/snake_fsm.o $(BUILD_DIR)/snake_api.o
FRONTEND_OBJECT := $(BUILD_DIR)/frontend.o

.PHONY: all tetris snake backend test clean

all: tetris snake

tetris: $(TETRIS_APP) $(TETRIS_LIBRARY)

snake: $(SNAKE_APP)

backend: $(TETRIS_LIBRARY)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/tetris_object.o: ../../brick_game/tetris/object.c ../../brick_game/tetris/tetris.h ../../brick_game/tetris/highscore.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/tetris_highscore.o: ../../brick_game/tetris/highscore.c ../../brick_game/tetris/highscore.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(TETRIS_LIBRARY): $(TETRIS_OBJECTS)
	$(AR) rcs $@ $^

$(FRONTEND_OBJECT): frontend.cpp frontend.h ../../brick_game/game_api.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/tetris_main.o: tetris_cli_main.c frontend.h ../../brick_game/tetris/tetris.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(TETRIS_APP): $(BUILD_DIR)/tetris_main.o $(FRONTEND_OBJECT) $(TETRIS_LIBRARY)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/snake_model.o: ../../brick_game/snake/src/snake.cpp ../../brick_game/snake/inc/snake.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/snake_game_model.o: ../../brick_game/snake/src/game_model.cpp ../../brick_game/snake/inc/game_model.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/snake_fsm.o: ../../brick_game/snake/src/fsm.cpp ../../brick_game/snake/inc/fsm.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/snake_api.o: ../../brick_game/game_api.cpp ../../brick_game/game_api.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/snake_main.o: snake_cli_main.cpp frontend.h ../../brick_game/game_api.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(SNAKE_APP): $(SNAKE_OBJECTS) $(BUILD_DIR)/snake_main.o $(FRONTEND_OBJECT)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/test_tetris.o: ../../tests/test_tetris.c ../../brick_game/tetris/tetris.h ../../brick_game/tetris/highscore.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/test_snake.o: ../../tests/test_snake.cpp ../../brick_game/snake/inc/game_model.h ../../brick_game/snake/inc/fsm.h | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TETRIS_TESTS): $(BUILD_DIR)/test_tetris.o $(TETRIS_OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@ $(CHECK_LIBS)

$(SNAKE_TESTS): $(BUILD_DIR)/test_snake.o $(BUILD_DIR)/snake_model.o $(BUILD_DIR)/snake_game_model.o $(BUILD_DIR)/snake_fsm.o
	$(CXX) $(CXXFLAGS) $^ -o $@ -lgtest_main -lgtest -pthread

test: $(TETRIS_TESTS) $(SNAKE_TESTS)
	./$(TETRIS_TESTS)
	./$(SNAKE_TESTS)

clean:
	rm -rf $(BUILD_DIR)