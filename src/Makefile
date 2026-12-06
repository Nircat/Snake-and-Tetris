CC = gcc
AR = ar
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic
CPPFLAGS = -Ibrick_game/tetris
LDLIBS = -lncurses
UNAME_S = $(shell uname -s)
ifeq ($(UNAME_S),Linux)
CHECK_LIBS = -lcheck -lsubunit -lm -pthread -lrt
else
CHECK_LIBS = -lcheck -lm -pthread
endif

BUILD_DIR = build
GUI_SRC = gui/cli/main.c
LIB_SOURCES = brick_game/tetris/object.c brick_game/tetris/highscore.c
LIB_HEADERS = brick_game/tetris/tetris.h brick_game/tetris/highscore.h
LIB_OBJECTS = $(patsubst brick_game/tetris/%.c,$(BUILD_DIR)/%.o,$(LIB_SOURCES))
LIBRARY = $(BUILD_DIR)/libs21_tetris.a
APP = $(BUILD_DIR)/tetris
TEST_SOURCE = tests/test_tetris.c
TEST_OBJECT = $(BUILD_DIR)/test_tetris.o
TEST_APP = $(BUILD_DIR)/tetris_tests
COVERAGE_DIR = $(BUILD_DIR)/coverage
COVERAGE_OBJECTS = $(COVERAGE_DIR)/object.o $(COVERAGE_DIR)/highscore.o $(COVERAGE_DIR)/test_tetris.o
COVERAGE_APP = $(COVERAGE_DIR)/tetris_tests
FORMAT_DIRS = brick_game gui tests
FORMAT_STYLE = ../materials/linters/.clang-format

PREFIX ?= $(HOME)/.local
DESTDIR ?=

.PHONY: all install uninstall clean dvi dist test gcov_report clang-format

all: $(APP) $(LIBRARY)

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: brick_game/tetris/%.c $(LIB_HEADERS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(APP): $(GUI_SRC) $(LIBRARY) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(GUI_SRC) $(LIBRARY) -o $@ $(LDLIBS)

$(LIBRARY): $(LIB_OBJECTS)
	$(AR) rcs $@ $^

$(TEST_OBJECT): $(TEST_SOURCE) $(LIB_HEADERS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(TEST_APP): $(TEST_OBJECT) $(LIB_OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@ $(CHECK_LIBS)

test: $(TEST_APP)
	./$(TEST_APP)

MAKE_SHORT_FLAGS := $(firstword $(filter-out -% %=%,$(MAKEFLAGS)))

CF_ARGS :=
ifneq ($(findstring n,$(MAKE_SHORT_FLAGS)),)
CF_ARGS := -n --Werror
endif
ifneq ($(findstring i,$(MAKE_SHORT_FLAGS)),)
CF_ARGS := -i
endif

clang-format:
ifdef CF_ARGS
	+@find $(FORMAT_DIRS) -type f \( -name '*.c' -o -name '*.h' \) -exec clang-format $(CF_ARGS) --style=file:$(FORMAT_STYLE) {} +
else
	@echo "Usage: make clang-format -n (check) or make clang-format -i (fix)"; exit 1
endif
$(COVERAGE_DIR):
	mkdir -p $@

$(COVERAGE_DIR)/object.o: brick_game/tetris/object.c $(LIB_HEADERS) | $(COVERAGE_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) --coverage -O0 -c $< -o $@

$(COVERAGE_DIR)/highscore.o: brick_game/tetris/highscore.c $(LIB_HEADERS) | $(COVERAGE_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) --coverage -O0 -c $< -o $@

$(COVERAGE_DIR)/test_tetris.o: $(TEST_SOURCE) $(LIB_HEADERS) | $(COVERAGE_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) --coverage -O0 -c $< -o $@

$(COVERAGE_APP): $(COVERAGE_OBJECTS)
	$(CC) $(CFLAGS) --coverage $^ -o $@ $(CHECK_LIBS)

gcov_report: $(COVERAGE_APP)
	rm -f $(COVERAGE_DIR)/*.gcda
	./$(COVERAGE_APP)
	lcov --capture --directory $(COVERAGE_DIR) --output-file $(COVERAGE_DIR)/coverage.info --include '*/brick_game/tetris/*.c'
	genhtml $(COVERAGE_DIR)/coverage.info --output-directory $(COVERAGE_DIR)/html
	@echo "Coverage report: $(COVERAGE_DIR)/html/index.html"

dvi:
	@echo "Project documentation: ../README.md and ../materials/library-specification.md"

dist: | $(BUILD_DIR)
	tar -czf $(BUILD_DIR)/s21_tetris.tar.gz -C .. README.md materials/library-specification.md src/Makefile src/brick_game/tetris src/gui/cli/main.c src/tests/test_tetris.c

install: all
	install -d $(DESTDIR)$(PREFIX)/bin $(DESTDIR)$(PREFIX)/lib $(DESTDIR)$(PREFIX)/include/s21_tetris
	install -m 755 $(APP) $(DESTDIR)$(PREFIX)/bin/tetris
	install -m 644 $(LIBRARY) $(DESTDIR)$(PREFIX)/lib/libs21_tetris.a
	install -m 644 brick_game/tetris/tetris.h brick_game/tetris/highscore.h $(DESTDIR)$(PREFIX)/include/s21_tetris

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/tetris $(DESTDIR)$(PREFIX)/lib/libs21_tetris.a
	rm -f $(DESTDIR)$(PREFIX)/include/s21_tetris/tetris.h $(DESTDIR)$(PREFIX)/include/s21_tetris/highscore.h
	rmdir $(DESTDIR)$(PREFIX)/include/s21_tetris 2>/dev/null || true

clean:
	rm -rf $(BUILD_DIR)



