#include <cplib.h>
#include <stdio.h>

#define MAXN 1005

typedef long long ll;

char line[MAXN][MAXN];
int N;
int M;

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

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      if (line[i][j] != '#')
        continue;
      cntTrees++;

      for (int k = 1; k < N; k++) {
        int nextI = i + k;
        int nextJ = j + k;
        if (nextI < N && nextJ < M && line[i][nextJ] == '#' &&
            line[nextI][j] == '#' && line[nextI][nextJ] == '#')
          res++;
      }
    }
  }

  printf("TREEES: %d", cntTrees);
  printf("%lld", res);

  return 0;
}
