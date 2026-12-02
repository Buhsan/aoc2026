#include <cplib.h>
#include <stdio.h>

#define MAXN 1000005

typedef long long ll;


int pos[256];
char line[MAXN];
int currPos;
int N;

int calc (int curr, int next) {
  int res = 0;
  if (next > curr) {
    res += (next - curr);
  } else {
    res += (N - curr) + (next);
  }
  return res;
}

int comp(const void *a, const void *b) {
  const char* c1 = (const char*)a;
  const char* c2 = (const char*)b;
  if (*c1 == '0' && *c2 == '0') return 0;
  if (*c1 == '0') return 1;
  if (*c2 == '0') return -1;

  int d1 = calc(currPos, pos[*c1]);
  int d2 = calc(currPos, pos[*c2]);
  if (d1 > d2) return -1;
  if (d1 < d2) return 1;
  return 0;
}


int main() {
  int num;
  ll res = 0;
  //roygbv
  N = 6;
  int curr = 0;
  pos['r'] = 0;
  pos['o'] = 1;
  pos['y'] = 2;
  pos['g'] = 3;
  pos['b'] = 4;
  pos['v'] = 5;
  scanf("%s", line);
  int n = strlen(line);

  for (int i = 0; i < n; i++) {
    //puts("a");
    qsort(line, n, sizeof(line[0]), comp);
    int c = line[0];
    line[0] = '0';
    int next = pos[c];
    res += calc(currPos, next);
    currPos = next;
  }
  printf("%lld\n", res);

  return 0;
}
