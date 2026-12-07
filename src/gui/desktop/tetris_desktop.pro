QT += widgets
CONFIG += c++20
TEMPLATE = app
TARGET = tetris_desktop
DESTDIR = $$_PRO_FILE_PWD_/build/tetris
OBJECTS_DIR = $$_PRO_FILE_PWD_/build/tetris/obj
MOC_DIR = $$_PRO_FILE_PWD_/build/tetris/moc

INCLUDEPATH += $$_PRO_FILE_PWD_/../../brick_game
INCLUDEPATH += $$_PRO_FILE_PWD_/../../brick_game/tetris

SOURCES += \
    main.cpp \
    main_window.cpp \
    game_field.cpp \
    ../../brick_game/tetris/object.c \
    ../../brick_game/tetris/highscore.c

HEADERS += \
    main_window.h \
    game_field.h \
    ../../brick_game/game_api.h \
    ../../brick_game/tetris/tetris.h \
    ../../brick_game/tetris/highscore.h