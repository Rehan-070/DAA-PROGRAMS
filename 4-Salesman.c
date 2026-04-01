#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

#define N 4

int finalPath[N + 1];
bool visited[N];
int finalCost = INT_MAX;

// Copy current solution
void copyToFinal(int currPath[]) {
    for (int i = 0; i < N; i++)
        finalPath[i] = currPath[i];

    finalPath[N] = currPath[0];
}

// Recursive Branch and Bound
void tspBranchBound(int graph[N][N], int currPath[],
                    int currCost, int level) {

    // All cities visited
    if (level == N) {
        if (graph[currPath[level - 1]][currPath[0]] != 0) {
            int totalCost = currCost +
                            graph[currPath[level - 1]][currPath[0]];

            if (totalCost < finalCost) {
                copyToFinal(currPath);
                finalCost = totalCost;
            }
        }
        return;
    }

    // Try all possible cities
    for (int i = 0; i < N; i++) {
        if (!visited[i] &&
            graph[currPath[level - 1]][i] != 0) {

            int tempCost = currCost +
                           graph[currPath[level - 1]][i];

            // Bound condition
            if (tempCost < finalCost) {
                currPath[level] = i;
                visited[i] = true;

                tspBranchBound(graph, currPath,
                               tempCost, level + 1);

                visited[i] = false;
            }
        }
    }
}

int main() {
    int graph[N][N] = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    int currPath[N + 1];

    for (int i = 0; i < N; i++)
        visited[i] = false;

    currPath[0] = 0;   // Start from city 0
    visited[0] = true;

    tspBranchBound(graph, currPath, 0, 1);

    printf("Minimum cost = %d\n", finalCost);
    printf("Path: ");

    for (int i = 0; i <= N; i++)
        printf("%d ", finalPath[i]);

    return 0;
}