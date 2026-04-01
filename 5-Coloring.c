#include <stdio.h>
#include <stdbool.h>

#define V 4

// Check if color can be assigned
bool isSafe(int graph[V][V], int color[], int v, int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c)
            return false;
    }
    return true;
}

// Backtracking function
bool graphColoringUtil(int graph[V][V], int m,
                       int color[], int v) {
    // All vertices colored
    if (v == V)
        return true;

    // Try all colors
    for (int c = 1; c <= m; c++) {
        if (isSafe(graph, color, v, c)) {
            color[v] = c;

            if (graphColoringUtil(graph, m, color, v + 1))
                return true;

            // Backtrack
            color[v] = 0;
        }
    }

    return false;
}

// Main function
void graphColoring(int graph[V][V], int m) {
    int color[V] = {0};

    if (!graphColoringUtil(graph, m, color, 0)) {
        printf("Solution does not exist");
        return;
    }

    printf("Solution Exists:\n");
    for (int i = 0; i < V; i++)
        printf("Vertex %d -> Color %d\n", i, color[i]);
}

int main() {
    int graph[V][V] = {
        {0, 1, 1, 0},
        {1, 0, 1, 1},
        {1, 1, 0, 0},
        {0, 1, 0, 0}
    };

    int m = 3;

    graphColoring(graph, m);

    return 0;
}