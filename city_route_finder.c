#include <stdio.h>
#include <string.h>
#define MAX 10
#define INF 9999

char city[MAX][20];
int graph[MAX][MAX];
int n = 0;

int findCity(char name[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(city[i], name) == 0)
            return i;
    return -1;
}

void addCity(void) {
    if (n == MAX) {
        printf("\n[Full] Cannot add more cities (maximum %d).\n", MAX);
        return;
    }
    char name[20];
    printf("Enter city name: ");
    scanf("%19s", name);
    if (findCity(name) != -1) {
        printf("\n[Exists] %s is already added.\n", name);
        return;
    }
    strcpy(city[n], name);
    for (int i = 0; i <= n; i++)
        graph[n][i] = graph[i][n] = (i == n) ? 0 : INF;
    n++;
    printf("\n[Success] City %s added (index %d).\n", name, n - 1);
}

void addRoad(void) {
    char a[20], b[20];
    int d;
    if (n < 2) {
        printf("\n[Error] Add at least two cities first.\n");
        return;
    }
    printf("Enter first city: ");
    scanf("%19s", a);
    printf("Enter second city: ");
    scanf("%19s", b);
    printf("Enter distance in km: ");
    scanf("%d", &d);
    int i = findCity(a), j = findCity(b);
    if (i == -1 || j == -1 || i == j || d <= 0) {
        printf("\n[Error] Invalid cities or distance.\n");
        return;
    }
    graph[i][j] = graph[j][i] = d;
    printf("\n[Success] Road added: %s <-> %s (%d km)\n", city[i], city[j], d);
}

void displayMatrix(void) {
    if (n == 0) {
        printf("\n[Empty] No cities added yet.\n");
        return;
    }
    printf("\n--- Adjacency Matrix (distance in km, - means no road) ---\n");
    printf("%-10s", "");
    for (int i = 0; i < n; i++) printf("%-10s", city[i]);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%-10s", city[i]);
        for (int j = 0; j < n; j++) {
            if (graph[i][j] == INF) printf("%-10s", "-");
            else printf("%-10d", graph[i][j]);
        }
        printf("\n");
    }
}

void shortestPath(void) {
    char a[20], b[20];
    int dist[MAX], visited[MAX], parent[MAX];
    if (n < 2) {
        printf("\n[Error] Add at least two cities first.\n");
        return;
    }
    printf("Enter source city: ");
    scanf("%19s", a);
    printf("Enter destination city: ");
    scanf("%19s", b);
    int s = findCity(a), t = findCity(b);
    if (s == -1 || t == -1) {
        printf("\n[Error] City not found.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }
    dist[s] = 0;
    for (int k = 0; k < n; k++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        if (u == -1 || dist[u] == INF) break;
        visited[u] = 1;
        for (int v = 0; v < n; v++)
            if (!visited[v] && graph[u][v] != INF && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
    }
    if (dist[t] == INF) {
        printf("\n[No Route] No road connection between %s and %s.\n", city[s], city[t]);
        return;
    }
    int path[MAX], len = 0;
    for (int v = t; v != -1; v = parent[v])
        path[len++] = v;
    printf("\n[Shortest Route] ");
    for (int i = len - 1; i >= 0; i--) {
        printf("%s", city[path[i]]);
        if (i > 0) printf(" -> ");
    }
    printf("\nTotal distance: %d km\n", dist[t]);
}

void reachable(void) {
    char a[20];
    int visited[MAX] = {0}, queue[MAX], front = 0, rear = 0;
    printf("Enter starting city: ");
    scanf("%19s", a);
    int s = findCity(a);
    if (s == -1) {
        printf("\n[Error] City not found.\n");
        return;
    }
    visited[s] = 1;
    queue[rear++] = s;
    printf("\nCities reachable from %s (BFS order): ", city[s]);
    while (front < rear) {
        int u = queue[front++];
        printf("%s ", city[u]);
        for (int v = 0; v < n; v++)
            if (graph[u][v] != INF && graph[u][v] != 0 && !visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
    }
    printf("\n");
}

int main(void) {
    int choice;
    do {
        printf("\n=== City Route Finder (Graph) ===\n");
        printf("1. Add City\n2. Add Road (with distance)\n3. Display Adjacency Matrix\n");
        printf("4. Find Shortest Route\n5. Cities Reachable from a City (BFS)\n6. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }
        switch (choice) {
            case 1: addCity(); break;
            case 2: addRoad(); break;
            case 3: displayMatrix(); break;
            case 4: shortestPath(); break;
            case 5: reachable(); break;
            case 6: printf("\nExiting program. Goodbye!\n"); break;
            default: printf("\nInvalid choice! Select options 1 to 6.\n");
        }
    } while (choice != 6);
    return 0;
}
