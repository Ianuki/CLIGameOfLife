#ifndef GAME
#define GAME

#include <ncurses.h>
#include <iostream>
#include <vector>
#include <string>   

const int BOARD_WIDTH = 50;
const int BOARD_HEIGHT = 30;

class game {
    std::vector<std::string> legend = {
        "Space (Selecting: false): goes to the next generation",
        "Space (Selecting: true): inverts cell state",
        "Enter: toggles selection",
        "Arrow keys: moves selection cursor",
        "R: restarts"
    };

    std::vector<std::string> rules = {
        "Any cell with < 2 live neighbours dies",
        "Any cell with > 3 live neighbours dies",
        "Any dead cell with 3 live neighbours becomes a live cell"
    };

    private:
        bool running;
        bool selecting;
        int cursor_i, cursor_j;
        int generation;
        bool board[BOARD_WIDTH][BOARD_HEIGHT];
        WINDOW * board_window;

    public:
        game();

        void start();
        void end();

        void move_cursor_to(int i, int j);
        void move_cursor_in(int i, int j);

        int get_total_alive_neighbours(int, int);
        void update_board();
        void draw_interface();
        void draw_board();
        void draw_legend();
};

#endif