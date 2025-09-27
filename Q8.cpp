#include <iostream>
using namespace std;

#define N 4 

int maxFlags = 0;
int solution[N][N] = {0};
int temp[N][N] = {0};

void printSolution(int grid[N][N]) {
    cout << "\nOne Possible Maximum Flag Placement:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << grid[i][j] << " ";
        cout << endl;
    }
}
bool isSafe(int grid[N][N], int row, int col) {
    for (int i = 0; i < row; i++)
        if (grid[i][col] == 1)
            return false;
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (grid[i][j] == 1)
            return false;
    for (int i = row, j = col; i >= 0 && j < N; i--, j++)
        if (grid[i][j] == 1)
            return false;

    return true;
}
void solve(int row, int count) {
    if (row == N) {
        if (count > maxFlags) {
            maxFlags = count;
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    solution[i][j] = temp[i][j];
        }
        return;
    }
    for (int col = 0; col < N; col++) {
        if (isSafe(temp, row, col)) {
            temp[row][col] = 1;
            solve(row + 1, count + 1);
            temp[row][col] = 0;
        }
    }
    solve(row + 1, count);
}

int main() {
    solve(0, 0);

    cout << "Maximum number of flags that can be placed: " << maxFlags << endl;
    printSolution(solution);

    return 0;
}
