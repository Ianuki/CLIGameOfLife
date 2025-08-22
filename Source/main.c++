#include <ncurses.h>
#include <iostream>

#include "../Headers/game.h"

int main(int argc, char ** argv) {
    game game;
    game.start();
    game.end();
}