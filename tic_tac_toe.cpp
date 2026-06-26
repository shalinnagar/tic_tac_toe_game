#include <iostream>
#include <array>
using namespace std;

// 3x3 board
char board[3][3];

void initBoard() {
    char num = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = num++;
}

void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool checkWin(char player) {
    // Rows and Columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return true;
    }
    // Diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return true;
    return false;
}

bool checkDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O') return false;
    return true;
}

bool makeMove(int pos, char player) {
    if (pos < 1 || pos > 9) return false;
    int row = (pos - 1) / 3;
    int col = (pos - 1) % 3;
    if (board[row][col] == 'X' || board[row][col] == 'O') return false;
    board[row][col] = player;
    return true;
}

int main() {
    char replay;

    cout << "============================\n";
    cout << "   TIC TAC TOE - C++ Game   \n";
    cout << "============================\n";

    do {
        initBoard();
        char currentPlayer = 'X';
        bool gameOver = false;
        int move;

        cout << "\nPositions:\n";
        cout << " 1 | 2 | 3\n---+---+---\n 4 | 5 | 6\n---+---+---\n 7 | 8 | 9\n";

        while (!gameOver) {
            displayBoard();
            cout << "Player " << currentPlayer << ", enter position (1-9): ";
            cin >> move;

            if (!makeMove(move, currentPlayer)) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            if (checkWin(currentPlayer)) {
                displayBoard();
                cout << "🎉 Player " << currentPlayer << " WINS!\n";
                gameOver = true;
            } else if (checkDraw()) {
                displayBoard();
                cout << "It's a DRAW! Well played.\n";
                gameOver = true;
            } else {
                // Switch player
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nPlay again? (y/n): ";
        cin >> replay;

    } while (replay == 'y' || replay == 'Y');

    cout << "\nThanks for playing! Bye 👋\n";
    return 0;
}