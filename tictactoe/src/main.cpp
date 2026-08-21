// ============================================================
// Tic-Tac-Toe (console, 2-player)
// A beginner-friendly first "real" C++ project.
// ============================================================

#include <iostream>
#include <array>
#include <string>

// We represent the 3x3 board as a flat array of 9 characters.
// Positions are numbered 1-9 like a phone keypad / calculator:
//   1 | 2 | 3
//   4 | 5 | 6
//   7 | 8 | 9
using Board = std::array<char, 9>;

// Prints the current board state to the console.
void printBoard(const Board& board) {
    std::cout << "\n";
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            int i = row * 3 + col;
            std::cout << " " << board[i];
            if (col < 2) std::cout << " |";
        }
        std::cout << "\n";
        if (row < 2) std::cout << "-----------\n";
    }
    std::cout << "\n";
}

// Checks if the given player ('X' or 'O') has won.
// We just brute-force check all 8 possible winning lines.
bool checkWin(const Board& board, char player) {
    static const int winningLines[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8}, // rows
        {0,3,6}, {1,4,7}, {2,5,8}, // columns
        {0,4,8}, {2,4,6}           // diagonals
    };

    for (const auto& line : winningLines) {
        if (board[line[0]] == player &&
            board[line[1]] == player &&
            board[line[2]] == player) {
            return true;
        }
    }
    return false;
}

// Checks if the board is completely full (used to detect a draw).
bool isBoardFull(const Board& board) {
    for (char c : board) {
        if (c != 'X' && c != 'O') return false; // still an empty cell
    }
    return true;
}

// Asks the current player for a move, validates it, and applies it.
// Keeps re-prompting until a valid move is entered.
void takeTurn(Board& board, char player) {
    int choice = 0;

    while (true) {
        std::cout << "Player " << player << ", enter a position (1-9): ";
        std::cin >> choice;

        // Handle non-numeric input (e.g. user types a letter)
        if (std::cin.fail()) {
            std::cin.clear();                 // reset error flag
            std::cin.ignore(1000, '\n');      // discard bad input
            std::cout << "That's not a number. Try again.\n";
            continue;
        }

        if (choice < 1 || choice > 9) {
            std::cout << "Please enter a number between 1 and 9.\n";
            continue;
        }

        int index = choice - 1;
        if (board[index] == 'X' || board[index] == 'O') {
            std::cout << "That spot is already taken. Try again.\n";
            continue;
        }

        board[index] = player;
        break; // valid move made, exit the loop
    }
}

int main() {
    // Start with a board of 9 empty cells, labeled '1' to '9'
    // so the player can see which number corresponds to which cell.
    Board board = {'1','2','3','4','5','6','7','8','9'};

    char currentPlayer = 'X';
    bool gameOver = false;

    std::cout << "=== Tic-Tac-Toe ===\n";
    std::cout << "Players take turns entering a number 1-9 to place their mark.\n";

    while (!gameOver) {
        printBoard(board);
        takeTurn(board, currentPlayer);

        if (checkWin(board, currentPlayer)) {
            printBoard(board);
            std::cout << "Player " << currentPlayer << " wins!\n";
            gameOver = true;
        } else if (isBoardFull(board)) {
            printBoard(board);
            std::cout << "It's a draw!\n";
            gameOver = true;
        } else {
            // Switch turns: X -> O, O -> X
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }

    return 0;
}
