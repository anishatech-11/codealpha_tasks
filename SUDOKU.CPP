#include <iostream>
using namespace std;

const int N = 9;

// Print the Sudoku board
void printBoard(int board[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++)
            cout << board[r][c] << " ";
        cout << "\n";
    }
}

// Find an empty cell (0 means unassigned)
bool findEmpty(int board[N][N], int &row, int &col) {
    for (row = 0; row < N; row++)
        for (col = 0; col < N; col++)
            if (board[row][col] == 0)
                return true;
    return false;
}

// Check if placing num at board[row][col] is valid
bool isValid(int board[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++)
        if (board[row][x] == num || board[x][col] == num)
            return false;

    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[startRow + i][startCol + j] == num)
                return false;

    return true;
}

// Solve using backtracking
bool solveSudoku(int board[N][N]) {
    int row, col;
    if (!findEmpty(board, row, col))
        return true; // Solved

    for (int num = 1; num <= 9; num++) {
        if (isValid(board, row, col, num)) {
            board[row][col] = num;
            if (solveSudoku(board)) return true;
            board[row][col] = 0; // Backtrack
        }
    }
    return false;
}

int main() {
    int board[N][N] = {
        {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    };

    cout << "Unsolved Sudoku:\n";
    printBoard(board);

    if (solveSudoku(board)) {
        cout << "\nSolved Sudoku:\n";
        printBoard(board);
    } else {
        cout << "No solution exists!\n";
    }
    return 0;
}
