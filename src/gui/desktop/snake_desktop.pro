QT += widgets
CONFIG += c++20
TEMPLATE = app
TARGET = snake_desktop

INCLUDEPATH += ../../brick_game
INCLUDEPATH += ../../brick_game/snake/inc

SOURCES += \
    main.cpp \
    main_window.cpp \
    game_field.cpp \
    ../../brick_game/game_api.cpp \
    ../../brick_game/snake/src/snake.cpp \
    ../../brick_game/snake/src/game_model.cpp \
    ../../brick_game/snake/src/fsm.cpp

HEADERS += \
    main_window.h \
    game_field.h \
    ../../brick_game/game_api.h \
    ../../brick_game/snake/inc/game_types.h \
    ../../brick_game/snake/inc/snake.h \
    ../../brick_game/snake/inc/game_model.h \
    ../../brick_game/snake/inc/fsm.h