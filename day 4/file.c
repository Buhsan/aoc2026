#include <cplib.h>
#include <stdio.h>

#define MAXN 100005

typedef long long ll;

char line[MAXN];
int N;
int M;

//int dirs[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}};
//int dirs[8][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {-1, -1}, {-1, 1}, {1, -1}};


bool check(ll k) {
  bool works = true;
  int n = strlen(line);
  for (int offset = 0; offset < k && works; offset++) {
    char prev = '?';
    for (int i = offset; i < n; i += k) {
      if (line[i] == '?') continue;
      if (prev == '?') {
        prev = line[i];
      } else if (line[i] != prev) {
        works = false;
        break;
      }
    }
  }

  return works;
}

//rgbrgb
int main() {
  size_t n = 0;
  while (scanf("%s", line + n) == 1) {
    n += strlen(line + n);
  }

  printf("n: %zu\n", n);
  //printf("%s\n", line);

  for (ll k = 1; k <= len; k++) {
    if (check(k)) {
      printf("%lld\n", k);
      break;
    }
  }
  return 0;
}
