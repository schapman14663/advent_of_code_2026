#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 2500

int adj[MAX_ID][4];
int degree[MAX_ID] = {0};

void add_edge(int u, int v) {
  for (int i = 0; i < degree[u]; i++) {
    if (adj[u][i] == v) {
      return;
    }
  }
  adj[u][degree[u]++] = v;
  adj[v][degree[v]++] = u;
}
int grid[100][100];
int pos_r[MAX_ID];
int pos_c[MAX_ID];
int visited[MAX_ID] = {0};

void place_node(int id, int r, int c) {
  grid[r][c] = id;
  pos_r[id] = r;
  pos_c[id] = c;
  visited[id] = 1;
}

void build_grid(int N, int start_corner) {
  place_node(start_corner, 0, 0);

  for (int c = 1; c < N; c++) {
    int prev = grid[0][c - 1];
    for (int i = 0; i < degree[prev]; i++) {
      int next = adj[prev][i];
      if (!visited[next] && degree[next] <= 3) {
        place_node(next, 0, c);
        break;
      }
    }
  }

  for (int r = 1; r < N; r++) {
    for (int c = 0; c < N; c++) {
      int above = grid[r - 1][c];
      for (int i = 0; i < degree[above]; i++) {
        int next = adj[above][i];
        if (!visited[next]) {
          place_node(next, r, c);
          break;
        }
      }
    }
  }
}

void bfs(int start, int dist[]) {
  for (int i = 0; i < MAX_ID; i++) {
    dist[i] = -1;
  }

  int queue[MAX_ID];
  int head = 0;
  int tail = 0;

  dist[start] = 0;
  queue[tail++] = start;

  while (head < tail) {
    int curr = queue[head++];

    for (int i = 0; i < degree[curr]; i++) {
      int next = adj[curr][i];
      if (dist[next] == -1) {
        dist[next] = dist[curr] + 1;
        queue[tail++] = next;
      }
    }
  }
}

int puzzle_six() {

  FILE *file = fopen(
      "/Users/simonchapman/Coding/advent_of_code_2026/src/puzzle_six/input.txt",
      "r");
  if (file == NULL) {
    perror("Failed to open file");
    return -1;
  }

  char line[256];
  const char *delims = "-, \n";

  while (fgets(line, sizeof(line), file)) {
    char *token = strtok(line, delims);
    if (!token) {
      continue;
    }

    int u = atoi(token);

    while ((token = strtok(NULL, delims)) != NULL) {
      int v = atoi(token);
      add_edge(u, v);
    }
  }

  int total_nodes = 0;
  int corners[4];
  int c_count = 0;

  for (int i = 0; i < MAX_ID; i++) {
    if (degree[i] > 0) {
      total_nodes++;
      if (degree[i] == 2) {
        corners[c_count++] = i;
      }
    }
  }

  int N = (int)round(sqrt(total_nodes));
  int dist[4][MAX_ID];

  for (int c = 0; c < 4; c++) {
    bfs(corners[c], dist[c]);
  }

  for (int i = 0; i < MAX_ID; i++) {
    if (degree[i] > 0 && dist[0][i] == N - 1 && dist[1][i] == N - 1 &&
        dist[2][i] == N - 1 && dist[3][i] == N - 1) {
      printf("Middle light ID: %d\n", i);
      break;
    }
  }
  build_grid(N, corners[0]);

  double dr1 = pos_r[2] - pos_r[1];
  double dc1 = pos_c[2] - pos_c[1];
  double dr2 = pos_r[3] - pos_r[1];
  double dc2 = pos_c[3] - pos_c[1];

  double dX1 = 29.0 - 47.0;
  double dY1 = 59.0 - 30.0;
  double dX2 = 56.0 - 47.0;
  double dY2 = 35.0 - 30.0;

  double D = dr1 * dc2 - dc1 * dr2;
  double a = (dX1 * dc2 - dc1 * dX2) / D;
  double b = (dr1 * dX2 - dX1 * dr2) / D;
  double d = (dY1 * dc2 - dc1 * dY2) / D;
  double e = (dr1 * dY2 - dY1 * dr2) / D;

  double X_2026 =
      47.0 + a * (pos_r[2026] - pos_r[1]) + b * (pos_c[2026] - pos_c[1]);
  double Y_2026 =
      30.0 + d * (pos_r[2026] - pos_r[1]) + e * (pos_c[2026] - pos_c[1]);

  printf("Light 2026 coordinates: %d,%d\n", (int)round(X_2026),
         (int)round(Y_2026));
  fclose(file);
  return 0;
}
