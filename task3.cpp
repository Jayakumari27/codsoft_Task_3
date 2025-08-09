#include <iostream>
using namespace std;

// 3x3 board for the game
char board[3][3];

// Current player ('X' or 'O')
char currentPlayer;

// Function to initialize the game board
void initializeBoard() {
    char start = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = start++;
}

// Function to display the current board
void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        if (i < 2) cout << "\n-----------\n";
    }
    cout << "\n\n";
}

// Function to switch the player
void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

// Function to update the board with player's move
bool updateBoard(int position) {
    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    // Check if the selected cell is already used
    if (board[row][col] == 'X' || board[row][col] == 'O') {
        return false;
    }

    board[row][col] = currentPlayer;
    return true;
}

// Function to check if the current player has won
bool checkWin() {
    // Check rows, columns and diagonals
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == currentPlayer &&
             board[i][1] == currentPlayer &&
             board[i][2] == currentPlayer) ||
            (board[0][i] == currentPlayer &&
             board[1][i] == currentPlayer &&
             board[2][i] == currentPlayer))
            return true;
    }

    if ((board[0][0] == currentPlayer &&
         board[1][1] == currentPlayer &&
         board[2][2] == currentPlayer) ||
        (board[0][2] == currentPlayer &&
         board[1][1] == currentPlayer &&
         board[2][0] == currentPlayer))
        return true;

    return false;
}

// Function to check if the board is full (draw)
bool checkDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
    return true;
}

int main() {
    char playAgain;

    do {
        initializeBoard();             // Set up the board
        currentPlayer = 'X';           // Start with player 'X'
        bool gameOver = false;

        cout << "Welcome to Tic-Tac-Toe Game!\n";

        while (!gameOver) {
            displayBoard();
            int move;

            // Prompt player input
            cout << "Player " << currentPlayer << ", enter your move (1-9): ";
            cin >> move;

            // Validate and update board
            if (move < 1 || move > 9 || !updateBoard(move)) {
                cout << "Invalid move! Try again.\n";
                continue;
            }

            // Check for win
            if (checkWin()) {
                displayBoard();
                cout << "Player " << currentPlayer << " wins!\n";
                gameOver = true;
            }
            // Check for draw
            else if (checkDraw()) {
                displayBoard();
                cout << "The game is a draw!\n";
                gameOver = true;
            }
            // Continue the game
            else {
                switchPlayer();
            }
        }

        // Ask if players want to play again
        cout << "Do you want to play again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "Thanks for playing Tic-Tac-Toe!\n";
    return 0;
}
