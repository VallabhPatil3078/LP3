#include <bits/stdc++.h>
using namespace std;

bool isSafe(vector<vector<int>>& board, int row, int col, int n) {
    // Check column
    for (int i = 0; i < row; i++)
        if (board[i][col] == 1)
            return false;

    // Check upper-left diagonal
    for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--)
        if (board[i][j] == 1)
            return false;

    // Check upper-right diagonal
    for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++)
        if (board[i][j] == 1)
            return false;

    return true;
}

bool solveNQueens(vector<vector<int>>& board, int row, int n) {
    if (row == n)
        return true; // All queens placed

    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col, n)) {
            board[row][col] = 1;

            if (solveNQueens(board, row + 1, n))
                return true;

            board[row][col] = 0; // Backtrack
        }
    }
    return false;
}

int main() {
    int n, first_col;
    cout << "Enter size of board (n): ";
    cin >> n;
    cout << "Enter column (0 to n-1) where first Queen is placed in row 0: ";
    cin >> first_col;

    vector<vector<int>> board(n, vector<int>(n, 0));
    board[0][first_col] = 1; // Place first queen

    if (solveNQueens(board, 1, n)) {
        cout << "\nFinal N-Queens solution:\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << (board[i][j] ? "Q " : ". ");
            cout << endl;
        }
    } else {
        cout << "No solution possible with first queen at column " << first_col << endl;
    }

    return 0;
}
