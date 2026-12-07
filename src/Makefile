MAKE ?= make
PREFIX ?= $(HOME)/.local
DESTDIR ?=
BUILD_DIR := build

CLI_DIR := gui/cli
DESKTOP_DIR := gui/desktop

.PHONY: all tetris snake desktop desktop-snake build-desktop build-desktop-snake test install uninstall clean dvi dist

all: tetris snake desktop desktop-snake

tetris:
	$(MAKE) -C $(CLI_DIR) tetris

snake:
	$(MAKE) -C $(CLI_DIR) snake

desktop:
	$(MAKE) -C $(DESKTOP_DIR) build-desktop

desktop-snake:
	$(MAKE) -C $(DESKTOP_DIR) build-desktop-snake

test:
	$(MAKE) -C $(CLI_DIR) test

install: all
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 $(CLI_DIR)/build/tetris $(DESTDIR)$(PREFIX)/bin/tetris
	install -m 755 $(CLI_DIR)/build/snake $(DESTDIR)$(PREFIX)/bin/snake
	install -m 755 $(DESKTOP_DIR)/build/tetris/tetris_desktop $(DESTDIR)$(PREFIX)/bin/tetris_desktop
	install -m 755 $(DESKTOP_DIR)/build/snake/snake_desktop $(DESTDIR)$(PREFIX)/bin/snake_desktop

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/tetris $(DESTDIR)$(PREFIX)/bin/snake \
		$(DESTDIR)$(PREFIX)/bin/tetris_desktop $(DESTDIR)$(PREFIX)/bin/snake_desktop

clean:
	$(MAKE) -C $(CLI_DIR) clean
	$(MAKE) -C $(DESKTOP_DIR) clean
	rm -rf $(BUILD_DIR)

dvi:
	@echo "Project documentation: ../README.md and ../materials/library-specification.md"

$(BUILD_DIR):
	mkdir -p $@

dist: | $(BUILD_DIR)
	tar -czf $(CURDIR)/$(BUILD_DIR)/brickgame.tar.gz \
		-C .. \
		--exclude='src/build' \
		--exclude='src/brick_game/*/build' \
		--exclude='src/gui/desktop/*.o' \
		--exclude='src/gui/desktop/moc_*.cpp' \
		--exclude='src/gui/desktop/build' \
		README.md materials src
