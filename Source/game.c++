#include <ncurses.h>
#include <string>
#include <iostream>

#include "../Headers/game.h"
#include "../Headers/math.h"

int board_offset_x = 4;
int board_offset_y = 2;

game::game() {
    this->running = false;
    this->generation = 0;
    this->selecting = false;
    this->cursor_i = 0;
    this->cursor_j = 0;

    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            this->board[i][j] = false;
        }
    }

    int starting_i = BOARD_WIDTH / 2;
    int starting_j = BOARD_HEIGHT / 2;
    
    this->board[starting_i][starting_j] = true;
    this->board[starting_i - 1][starting_j] = true;
    this->board[starting_i + 1][starting_j] = true;
    this->board[starting_i + 1][starting_j + 1] = true;
    this->board[starting_i][starting_j - 1] = true;
}

void game::move_cursor_to(int i, int j) {
    this->cursor_i = i;
    this->cursor_j = j;
}

void game::move_cursor_in(int i, int j) {
    this->cursor_i += i;
    this->cursor_j += j;
}

void game::draw_interface() {
    attron(COLOR_PAIR(1));
    mvaddstr(
        board_offset_y - 1,
        board_offset_x + BOARD_WIDTH * 2 + 2,
        "[[ INFO ]]"   
    );
    
    attroff(COLOR_PAIR(1));
    if (this->selecting) {
        mvaddstr(
            board_offset_y + 1,
            board_offset_x + BOARD_WIDTH * 2 + 2,
            "Selecting: true"   
        );
    }
    else {
        mvaddstr(
            board_offset_y + 1,
            board_offset_x + BOARD_WIDTH * 2 + 2,
            "Selecting: false"   
        );
    }

    std::string coordinates = std::to_string(this->cursor_i) + ", " + std::to_string(this->cursor_j);
    mvaddstr(
        board_offset_y + 2,
        board_offset_x + BOARD_WIDTH * 2 + 2,
        coordinates.c_str()
    );

    std::string generation = "Generation: " + std::to_string(this->generation);
    mvaddstr(
        board_offset_y + 3,
        board_offset_x + BOARD_WIDTH * 2 + 2,
        generation.c_str()
    );

    attron(COLOR_PAIR(1));
    mvaddstr(
        board_offset_y + 5,
        board_offset_x + BOARD_WIDTH * 2 + 2,
        "[[ LEGEND ]]"   
    );

    attroff(COLOR_PAIR(1));
    for (int i = 0; i < (int)game::legend.size(); i++) {
        mvaddstr(
            board_offset_y + 7 + i,
            board_offset_x + BOARD_WIDTH * 2 + 2,
            game::legend[i].c_str()
        );
    }

    attron(COLOR_PAIR(1));
    mvaddstr(
        board_offset_y + 8 + game::legend.size(),
        board_offset_x + BOARD_WIDTH * 2 + 2,
        "[[ Rules ]]"   
    );

    attroff(COLOR_PAIR(1));
    for (int i = 0; i < (int)game::rules.size(); i++) {
        mvaddstr(
            board_offset_y + 10 + game::legend.size() + i,
            board_offset_x + BOARD_WIDTH * 2 + 2,
            game::rules[i].c_str()
        );
    }
}

void game::draw_board() {
    box(this->board_window, 0, 0);

    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {
            if (this->board[i][j]) {
                mvwaddstr(
                    this->board_window,
                    j + 1,
                    i * 2 + 1,
                    "# "
                );
            }
            else {
                mvwaddstr(
                    this->board_window,
                    j + 1,
                    i * 2 + 1,
                    "  "
                );
            }
        }
    }

    wrefresh(this->board_window);
}

int game::get_total_alive_neighbours(int i, int j) {
    int total_alive_neighbours = 0;
    int i_index, j_index;

    for (int k = -1; k < 2; k++) {
        for (int l = -1; l < 2; l++) {
            if (k == 0 && l == 0) {
                continue;
            }

            i_index = k + i;
            j_index = l + j;

            if ((i_index > 0 && i_index < BOARD_WIDTH) && (j_index > 0 && j_index < BOARD_HEIGHT)) {
                total_alive_neighbours += this->board[i_index][j_index];
            }
        }
    }

    return total_alive_neighbours;
}

void game::update_board() {
    bool spare_board[BOARD_WIDTH][BOARD_HEIGHT];
    int total_alive_neighbours = 0;

    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {    
            spare_board[i][j] = this->board[i][j];

            total_alive_neighbours = game::get_total_alive_neighbours(i, j);

            if (total_alive_neighbours < 2) {
                spare_board[i][j] = false;
            }
            else if (total_alive_neighbours > 3) {
                spare_board[i][j] = false;
            }
            else if (total_alive_neighbours == 3 && !this->board[i][j]) {
                spare_board[i][j] = true;
            }
        }
    }

    for (int i = 0; i < BOARD_WIDTH; i++) {
        for (int j = 0; j < BOARD_HEIGHT; j++) {    
            this->board[i][j] = spare_board[i][j];
        }
    }

    this->generation += 1;
}

void game::start() {
    this->running = true;

    initscr();			
  	noecho();
    start_color();
    curs_set(0);
    intrflush(stdscr, FALSE);
    keypad(stdscr, TRUE);

    init_pair(1, COLOR_YELLOW, COLOR_BLACK);
    init_pair(0, COLOR_WHITE, COLOR_BLACK);

    this->board_window = subwin(
        stdscr, 
        BOARD_HEIGHT + 2, 
        BOARD_WIDTH * 2 + 2, 
        board_offset_y - 1, 
        board_offset_x - 1
    );

    draw_interface();
    draw_board();
    refresh();

    int input;

    while (this->running) {
        input = getch();
        flushinp();

        erase();

        if (input == 259) {
            this->cursor_j -= 1;
        }
        else if (input == 258) {
            this->cursor_j += 1;
        }
        else if (input == 260) {
            this->cursor_i -= 1;
        }
        else if (input == 261) {
            this->cursor_i += 1;
        }

        if (input == 32) {
            if (!this->selecting) {
                this->update_board();
            }
            else {
                this->board[this->cursor_i][this->cursor_j] = !this->board[this->cursor_i][this->cursor_j];
            }
        }
        else if (input == 10) {
            this->selecting = !this->selecting;
        }
        else if (input == (int)'r' || input == (int)'R') {
            this->generation = 0;

            for (int i = 0; i < BOARD_WIDTH; i++) {
                for (int j = 0; j < BOARD_HEIGHT; j++) {
                    this->board[i][j] = false;
                }
            }
        }

        draw_interface();
        draw_board();

        if (this->selecting) {
            mvwaddch(
                this->board_window,
                this->cursor_j + 1,
                (this->cursor_i + 1) * 2,
                '<'
            );
        }

        refresh();
    }
}

void game::end() {
    this->running = false;
    endwin();
}