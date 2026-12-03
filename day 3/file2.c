#include <cplib.h>
#include <stdio.h>

#define MAXN 1005

typedef long long ll;

char line[MAXN][MAXN];
int N;
int M;
// bool visited[MAXN][MAXN];

int dirs[4][2] = {{0, 1}, {1, 0}, {-1, 0}, {0, -1}};

bool check(int n, bool flag) { return (n >= 0 && (flag ? n < M : n < N)); }

int main() {
  int i = 0;
  int cntTrees = 0;
  while (scanf("%s", line[i]) == 1) {
    i++;
  }
  N = i;
  M = strlen(line[0]);

  for (int i = 0; i < N; i++) {
    printf("%s\n", line[i]);
  }

  ll res = 0;

  /*for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      if (line[i][j] != '#') continue;
      cntTrees++;

      for (int k = 1; k < N; k++) {
        int nextI = i + k;
        int nextJ = j + k;
        if (nextI < N && nextJ < M && line[i][nextJ] == '#' && line[nextI][j] ==
  '#' && line[nextI][nextJ] == '#') res++;
      }
    }
  }*/

  for (int a = 0; a < N * M; a++) {
    for (int b = 0; b < N * M; b++) {
      if (a == b)
        continue;
      int y1 = a / M;
      int x1 = a % M;
      int y2 = b / M;
      int x2 = b % M;
      if (line[y1][x1] != '#' || line[y2][x2] != '#')
        continue;

      int dx = x2 - x1;
      int dy = y2 - y1;
      // dx, dy => -dy, dx

      int x3 = x1 - dy;
      int y3 = y1 + dx;
      int x4 = x2 - dy;
      int y4 = y2 + dx;
      if (check(x3, true) && check(x4, true) && check(y3, false) &&
          check(y4, false) && line[y3][x3] == '#' && line[y4][x4] == '#')
        res++;
    }
  }

  printf("TREEES: %d\n", cntTrees);
  printf("res: %lld\n", res / 4);

  return 0;
}
