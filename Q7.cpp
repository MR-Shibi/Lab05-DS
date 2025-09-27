#include <iostream>
using namespace std;

#define N 5

void printSolution(int solution[N][N]) {
    cout << "\nSolution Path (Lion's Path):\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << solution[i][j] << " ";
        cout << endl;
    }
}

bool isSafe(int maze[N][N], int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1);
}

bool solveMazeUtil(int maze[N][N], int x, int y, int solution[N][N]) {
    if (x == N - 1 && y == N - 1) {
        solution[x][y] = 1;
        return true;
    }
    if (isSafe(maze, x, y)) {
        solution[x][y] = 1;
        if (solveMazeUtil(maze, x, y + 1, solution))
            return true;
        if (solveMazeUtil(maze, x + 1, y, solution))
            return true;
        solution[x][y] = 0;
        return false;
    }
    return false;
}
void solveMaze(int maze[N][N]) {
    int solution[N][N] = {0};

    if (solveMazeUtil(maze, 0, 0, solution)) {
        printSolution(solution);
    } else {
        cout << "No path exists for the lion to reach the meat!\n";
    }
}

int main() {
    int maze[N][N] = {
        {1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1},
        {0, 1, 0, 1, 1},
        {1, 0, 0, 1, 1},
        {1, 1, 1, 0, 1}
    };

    solveMaze(maze);
    return 0;
}
