#include <iostream>
#include <vector>
using namespace std;

bool isSafe(const vector<vector<int>>& board, int row, int col, int n) {
    // Check column above
    for (int i = 0; i < row; ++i) if (board[i][col] == 1) return false;

    // Check upper-left diagonal
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; --i, --j)
        if (board[i][j] == 1) return false;

    // Check upper-right diagonal
    for (int i = row - 1, j = col + 1; i >= 0 && j < n; --i, ++j)
        if (board[i][j] == 1) return false;

    return true;
}

// Solve placing exactly one queen per row (respecting any pre-placed queen).
bool solveNQueens(vector<vector<int>>& board, int row, int n) {
    if (row == n) return true; // all rows processed

    // If there's already a queen in this row, it must be respected.
    for (int c = 0; c < n; ++c) {
        if (board[row][c] == 1) {
            // Check whether that fixed queen is safe wrt earlier rows
            if (!isSafe(board, row, c, n)) return false;
            return solveNQueens(board, row + 1, n);
        }
    }

    // No queen in this row yet — try all columns
    for (int c = 0; c < n; ++c) {
        if (isSafe(board, row, c, n)) {
            board[row][c] = 1;
            if (solveNQueens(board, row + 1, n)) return true;
            board[row][c] = 0; // backtrack
        }
    }
    return false;
}

int main() {
    int n;
    cout << "Enter value of N (size of chessboard): ";
    if (!(cin >> n) || n <= 0) return 0;

    vector<vector<int>> board(n, vector<int>(n, 0));

    int firstRow, firstCol;
    cout << "Enter position of the first Queen (row and column index starting from 0): ";
    if (!(cin >> firstRow >> firstCol)) return 0;

    // Validate provided position
    if (firstRow < 0 || firstRow >= n || firstCol < 0 || firstCol >= n) {
        cout << "Invalid position. Row/column must be in [0.." << n-1 << "].\n";
        return 0;
    }

    // Place the first queen
    board[firstRow][firstCol] = 1;

    // Start solving from row 0 so we ensure every row gets a queen
    if (solveNQueens(board, 0, n)) {
        cout << "\nFinal N-Queens Solution (1 means queen):\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) cout << board[i][j] << (j+1==n ? "" : " ");
            cout << '\n';
        }
    } else {
        cout << "No solution exists for the given position of the first queen.\n";
    }
    return 0;
}

// Enter value of N (size of chessboard): 4
// Enter position of the first Queen (row and column index starting from 0): 0 1

// Final N-Queens Solution (1 means queen):
// 0 1 0 0
// 0 0 0 1
// 1 0 0 0
// 0 0 1 0