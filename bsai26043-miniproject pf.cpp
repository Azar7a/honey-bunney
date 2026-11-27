#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

const int ROWS = 6;
const int COLS = 7;
const int MAGIC = 4444;

struct Game {
    char board[ROWS][COLS];
    int player;
    int score1;
    int score2;
    bool over;
};

char symbol_for(int player) {
    return player == 1 ? 'X' : 'O';
}

void new_game(Game &g) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            g.board[r][c] = '.';
    g.player = 1;
    g.over = false;
}

void print_board(const Game &g) {
    for (int c = 1; c <= COLS; c++)
        cout << setw(3) << c;
    cout << endl;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++)
            cout << setw(3) << g.board[r][c];
        cout << endl;
    }
}

int drop_piece(Game &g, int col) {
    for (int r = ROWS - 1; r >= 0; r--) {
        if (g.board[r][col] == '.') {
            g.board[r][col] = symbol_for(g.player);
            return r;
        }
    }
    return -1;
}

int count_dir(const Game &g, int row, int col, int dr, int dc) {
    char p = g.board[row][col];
    int count = 0;
    int r = row + dr;
    int c = col + dc;
    while (r >= 0 && r < ROWS && c >= 0 && c < COLS && g.board[r][c] == p) {
        count++;
        r += dr;
        c += dc;
    }
    return count;
}

bool check_win(const Game &g, int row, int col) {
    int dr[] = {0, 1, 1, 1};
    int dc[] = {1, 0, 1, -1};

    for (int i = 0; i < 4; i++) {
        int total = 1 + count_dir(g, row, col, dr[i], dc[i])
                      + count_dir(g, row, col, -dr[i], -dc[i]);
        if (total >= 4)
            return true;
    }
    return false;
}

bool is_draw(const Game &g) {
    for (int c = 0; c < COLS; c++)
        if (g.board[0][c] == '.')
            return false;
    return true;
}

void show_scores(const Game &g) {
    cout << "Player X: " << g.score1 << endl;
    cout << "Player O: " << g.score2 << endl;
}

bool save_game(const Game &g, const char *filename) {
    ofstream out(filename, ios::binary);
    if (!out)
        return false;

    int magic = MAGIC;
    out.write((char *)&magic, sizeof(magic));
    out.write((char *)&g, sizeof(Game));
    return true;
}

bool load_game(Game &g, const char *filename) {
    ifstream in(filename, ios::binary);
    if (!in)
        return false;

    int magic = 0;
    in.read((char *)&magic, sizeof(magic));
    if (!in || magic != MAGIC)
        return false;

    Game loaded;
    in.read((char *)&loaded, sizeof(Game));
    if (!in)
        return false;

    g = loaded;
    return true;
}

bool read_int(int &value) {
    cin >> value;
    if (cin.eof()) {
        value = 0;
        return true;
    }
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    cin.ignore(1000, '\n');
    return true;
}

void play_move(Game &g) {
    char sym = symbol_for(g.player);

    while (true) {
        int col;
        cout << "Player " << sym << ", choose a column (1-7): ";

        if (!read_int(col)) {
            cout << "Please enter a number. Try again." << endl;
            continue;
        }
        if (col < 1 || col > COLS) {
            cout << "Column " << col << " does not exist. Try again." << endl;
            continue;
        }

        int row = drop_piece(g, col - 1);
        if (row == -1) {
            cout << "Column " << col << " is full. Try again." << endl;
            continue;
        }

        print_board(g);

        if (check_win(g, row, col - 1)) {
            cout << "Player " << sym << " wins!" << endl;
            if (g.player == 1)
                g.score1++;
            else
                g.score2++;
            g.over = true;
        } else if (is_draw(g)) {
            cout << "The game is a draw!" << endl;
            g.over = true;
        } else {
            g.player = (g.player == 1) ? 2 : 1;
        }
        return;
    }
}

void print_menu() {
    cout << "\n===== CONNECT FOUR =====\n"
         << "1. New game\n"
         << "2. Play a move\n"
         << "3. Save game\n"
         << "4. Load game\n"
         << "5. Show scores\n"
         << "0. Exit\n"
         << "Choice: ";
}

int main() {
    Game game;
    game.score1 = 0;
    game.score2 = 0;
    new_game(game);

    int choice = -1;
    while (choice != 0) {
        print_menu();
        if (!read_int(choice)) {
            cout << "Please enter a number.\n";
            choice = -1;
            continue;
        }

        switch (choice) {
        case 1:
            new_game(game);
            print_board(game);
            break;
        case 2:
            if (game.over)
                cout << "The game is over. Start a new game with option 1.\n";
            else
                play_move(game);
            break;
        case 3:
            if (save_game(game, "connect4.dat"))
                cout << "Game saved.\n";
            else
                cout << "Could not save the game.\n";
            break;
        case 4:
            if (load_game(game, "connect4.dat")) {
                cout << "Game loaded.\n";
                print_board(game);
            } else {
                cout << "Could not load the game (missing or invalid file).\n";
            }
            break;
        case 5:
            show_scores(game);
            break;
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}