#include <cplib.h>
#include <stdio.h>

#define MAXN 1000

typedef long long ll;

defVector(int, intVector)

int freq[MAXN][2];

int comp(const void *a, const void *b) {
  const int *x = (const int *)a;
  const int *y = (const int *)b;

  if (x[1] == 0 && y[1] == 0) return 0;
  if (x[1] == 0) return 1;
  if (y[1] == 0) return -1;

  if (x[1] > y[1]) return 1;
  if (x[1] < y[1]) return -1;
  return 0;
}

int main() {
  char line[256];
  int num;
  while(fgets(line, sizeof(line), stdin)) {
    if (sscanf(line, "%d", &num) == 1) {
      /*int num = atoi(line);
        if (num == 0) continue;*/
      freq[num][0] = num;
      freq[num][1]++;
    }
  }

  qsort(freq, (sizeof(freq) / sizeof(freq[0])), sizeof(freq[0]), comp);

  
  ll res = 1;

  for (int i = 0; i < 3; i++) {
    printf("num: %d -> %d\n", freq[i][0], freq[i][1]);
    res *= freq[i][0];
  }

  printf("%lld\n", res);

  return 0;
}
