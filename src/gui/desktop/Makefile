QMAKE ?= qmake6
MAKE ?= make
BUILD_DIR := build
TETRIS_BUILD_DIR := $(BUILD_DIR)/tetris
SNAKE_BUILD_DIR := $(BUILD_DIR)/snake

.PHONY: all build-desktop build-desktop-snake run-tetris run-snake clean

all: build-desktop build-desktop-snake

build-desktop: $(TETRIS_BUILD_DIR)/Makefile
	$(MAKE) -C $(TETRIS_BUILD_DIR)

build-desktop-snake: $(SNAKE_BUILD_DIR)/Makefile
	$(MAKE) -C $(SNAKE_BUILD_DIR)

$(TETRIS_BUILD_DIR)/Makefile: tetris_desktop.pro
	mkdir -p $(TETRIS_BUILD_DIR)
	$(QMAKE) -o $(CURDIR)/$@ $(CURDIR)/$<

$(SNAKE_BUILD_DIR)/Makefile: snake_desktop.pro
	mkdir -p $(SNAKE_BUILD_DIR)
	$(QMAKE) -o $(CURDIR)/$@ $(CURDIR)/$<

run-tetris: build-desktop
	./$(TETRIS_BUILD_DIR)/tetris_desktop

run-snake: build-desktop-snake
	./$(SNAKE_BUILD_DIR)/snake_desktop

clean:
	rm -rf $(BUILD_DIR) .qmake.stash
	rm -f *.o moc_*.cpp moc_predefs.h snake_desktop tetris_desktop
