int b0;
int b1;
int b2;
int b3;
int b4;
int b5;
int b6;
int b7;
int b8;

int get_cell(int idx) {
    if (idx == 0) return b0;
    if (idx == 1) return b1;
    if (idx == 2) return b2;
    if (idx == 3) return b3;
    if (idx == 4) return b4;
    if (idx == 5) return b5;
    if (idx == 6) return b6;
    if (idx == 7) return b7;
    return b8;
}

void set_cell(int idx, int value) {
    if (idx == 0) {
        b0 = value;
    } else if (idx == 1) {
        b1 = value;
    } else if (idx == 2) {
        b2 = value;
    } else if (idx == 3) {
        b3 = value;
    } else if (idx == 4) {
        b4 = value;
    } else if (idx == 5) {
        b5 = value;
    } else if (idx == 6) {
        b6 = value;
    } else if (idx == 7) {
        b7 = value;
    } else {
        b8 = value;
    }
}

void init_board() {
    int i = 0;
    while (i < 9) {
        set_cell(i, '1' + i);
        i = i + 1;
    }
}

void print_board() {
    putchar('\n');

    putchar(' '); putchar(get_cell(0)); putchar(' '); putchar('|'); putchar(' '); putchar(get_cell(1)); putchar(' '); putchar('|'); putchar(' '); putchar(get_cell(2)); putchar(' '); putchar('\n');
    putchar('-'); putchar('-'); putchar('-'); putchar('+'); putchar('-'); putchar('-'); putchar('-'); putchar('+'); putchar('-'); putchar('-'); putchar('-'); putchar('\n');
    putchar(' '); putchar(get_cell(3)); putchar(' '); putchar('|'); putchar(' '); putchar(get_cell(4)); putchar(' '); putchar('|'); putchar(' '); putchar(get_cell(5)); putchar(' '); putchar('\n');
    putchar('-'); putchar('-'); putchar('-'); putchar('+'); putchar('-'); putchar('-'); putchar('-'); putchar('+'); putchar('-'); putchar('-'); putchar('-'); putchar('\n');
    putchar(' '); putchar(get_cell(6)); putchar(' '); putchar('|'); putchar(' '); putchar(get_cell(7)); putchar(' '); putchar('|'); putchar(' '); putchar(get_cell(8)); putchar(' '); putchar('\n');

    putchar('\n');
}

int is_taken(int idx) {
    int v = get_cell(idx);
    if (v == 'X' || v == 'O') {
        return 1;
    }
    return 0;
}

int has_winner() {
    if (get_cell(0) == get_cell(1) && get_cell(1) == get_cell(2)) return 1;
    if (get_cell(3) == get_cell(4) && get_cell(4) == get_cell(5)) return 1;
    if (get_cell(6) == get_cell(7) && get_cell(7) == get_cell(8)) return 1;

    if (get_cell(0) == get_cell(3) && get_cell(3) == get_cell(6)) return 1;
    if (get_cell(1) == get_cell(4) && get_cell(4) == get_cell(7)) return 1;
    if (get_cell(2) == get_cell(5) && get_cell(5) == get_cell(8)) return 1;

    if (get_cell(0) == get_cell(4) && get_cell(4) == get_cell(8)) return 1;
    if (get_cell(2) == get_cell(4) && get_cell(4) == get_cell(6)) return 1;

    return 0;
}

int board_full() {
    int i = 0;
    while (i < 9) {
        if (!is_taken(i)) {
            return 0;
        }
        i = i + 1;
    }
    return 1;
}

void print_turn(int player) {
    putchar('P'); putchar('l'); putchar('a'); putchar('y'); putchar('e'); putchar('r'); putchar(' ');
    if (player == 1) {
        putchar('X');
    } else {
        putchar('O');
    }
    putchar(' '); putchar('t'); putchar('u'); putchar('r'); putchar('n'); putchar(':'); putchar(' ');
    putchar('('); putchar('1'); putchar('-'); putchar('9'); putchar(')'); putchar('\n');
}

int read_move() {
    while (1) {
        int c = getchar();

        if (c >= '1' && c <= '9') {
            int idx = c - '1';
            if (!is_taken(idx)) {
                return idx;
            }
        }
    }

    return 0;
}

void play_turn(int player) {
    int idx = read_move();
    if (player == 1) {
        set_cell(idx, 'X');
    } else {
        set_cell(idx, 'O');
    }
}

void print_winner(int player) {
    putchar('W'); putchar('i'); putchar('n'); putchar('n'); putchar('e'); putchar('r'); putchar(':'); putchar(' ');
    if (player == 1) {
        putchar('X');
    } else {
        putchar('O');
    }
    putchar('\n');
}

void print_draw() {
    putchar('D'); putchar('r'); putchar('a'); putchar('w'); putchar('\n');
}

int main() {
    int player = 1;

    init_board();
    print_board();

    while (1) {
        print_turn(player);
        play_turn(player);
        print_board();

        if (has_winner()) {
            print_winner(player);
            if (player == 1) {
                return 1;
            }
            return 2;
        }

        if (board_full()) {
            print_draw();
            return 0;
        }

        if (player == 1) {
            player = 2;
        } else {
            player = 1;
        }
    }

    return 0;
}
