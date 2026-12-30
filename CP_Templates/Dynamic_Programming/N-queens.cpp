#include <bits/stdc++.h>
using namespace std;

// int n = 4;

// bool isSafe(vector<string>& board, int row, int col) {
//     // check column
//     for (int i = 0; i < row; i++)
//         if (board[i][col] == 'Q') return false;

//     // check left diagonal
//     for (int i = row-1, j = col-1; i >= 0 && j >= 0; i--, j--)
//         if (board[i][j] == 'Q') return false;

//     // check right diagonal
//     for (int i = row-1, j = col+1; i >= 0 && j < n; i--, j++)
//         if (board[i][j] == 'Q') return false;

//     return true;
// }

// void solve(int row, vector<string>& board) {
//     if (row == n) {
//         // print solution
//         for (auto& r : board) cout << r << endl;
//         cout << "--------\n";
//         return;
//     }

//     for (int col = 0; col < n; col++) {
//         if (isSafe(board, row, col)) {
//             board[row][col] = 'Q';
//             solve(row + 1, board);
//             board[row][col] = '.'; // backtrack
//         }
//     }
// }

// int main() {
//     cin >> n;
//     vector<string> board(n, string(n, '.'));
//     solve(0, board);
// }


#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> queen;

bool isSafe(int row, int col) {
    for (int i = 0; i < row; i++) {
        if (queen[i] == col)
            return false;
        // diagonal checking 
        if (abs(queen[i] - col) == abs(i - row))// the cells at diagonal from a cell has |r1-r2| == |c1 - c2|
            return false;                        
    }
    return true;
}

int solve(int row) {

    if (row == n) {
        return 1;
    }

    for (int col = 0; col < n; col++) {
        if (isSafe(row, col)) {
            queen[row] = col;
         solve(row + 1);
         queen[row] = -1;
        }
    }

}

int main() {
    cin >> n;
    queen.resize(n, -1);
    cout << solve(0);
    return 0;
}
