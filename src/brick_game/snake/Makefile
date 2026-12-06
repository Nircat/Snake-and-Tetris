CXX := g++
AR := ar
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinc -I..
LDLIBS := -lncurses

BUILD_DIR := build
APP := $(BUILD_DIR)/snake
LIBRARY := $(BUILD_DIR)/libs21_snake.a

BACKEND_SOURCES := \
	src/snake.cpp \
	src/game_model.cpp \
	src/fsm.cpp \
	../game_api.cpp

CLI_SOURCES := \
	../../gui/cli/main.cpp \
	../../gui/cli/frontend.cpp

BACKEND_OBJECTS := \
	$(BUILD_DIR)/snake.o \
	$(BUILD_DIR)/game_model.o \
	$(BUILD_DIR)/fsm.o \
	$(BUILD_DIR)/game_api.o

CLI_OBJECTS := $(BUILD_DIR)/main_cli.o $(BUILD_DIR)/frontend_cli.o

.PHONY: all backend clean

all: $(APP)

backend: $(LIBRARY)

$(APP): $(BACKEND_OBJECTS) $(CLI_OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

$(LIBRARY): $(BACKEND_OBJECTS)
	$(AR) rcs $@ $^

$(BUILD_DIR)/snake.o: src/snake.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/game_model.o: src/game_model.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/fsm.o: src/fsm.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/game_api.o: ../game_api.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/main_cli.o: ../../gui/cli/main.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/frontend_cli.o: ../../gui/cli/frontend.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)