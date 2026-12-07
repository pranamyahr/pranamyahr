#include <stdio.h>
#include <stdbool.h>

#define MAX 100


void dfs(int adj[MAX][MAX], int n, int vertex, bool visited[MAX]) {
    visited[vertex] = true;

    for (int i = 0; i < n; i++) {
        if (adj[vertex][i] == 1 && !visited[i]) {
            dfs(adj, n, i, visited);
        }
    }
}

int main() {
    int n;
    int adj[MAX][MAX];
    bool visited[MAX] = {false};

    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter the adjacency matrix (%d x %d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &adj[i][j]);
        }
    }


    dfs(adj, n, 0, visited);


    bool isConnected = true;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            isConnected = false;
            break;
        }
    }

    if (isConnected) {
        printf("The given graph is CONNECTED.\n");
    } else {
        printf("The given graph is NOT CONNECTED.\n");
    }

    return 0;
}
