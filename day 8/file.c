#include <cplib.h>
#include <stdio.h>
#include <limits.h>

#define MAXN 100005
#define MAXVAL 1000000

typedef long long ll;

char line[MAXN];
char seed[MAXN];

static ll findN(ll dist) {
  ll res = 0;

  ll low = 0;
  ll high = 1000000000LL;

  while (low < high) {
    ll mid = (high - low) / 2 + low;

    if (mid * (mid + 1) / 2 >= dist) {
      high = mid;
      res = mid;
    } else {
      low = mid + 1;
    }
  }

  return res;
}

static void solve(const char* seed, ll start, ll len, char* pass) {
  ll len0 = strlen(seed);
  for (int i = 0; i < len; i++) {
    ll pos = start + i;
    while (pos > len0) {
      ll n = findN(pos - len0);

      ll offset = (pos-len0) - (n * (n-1) / 2);
      pos = (2*n - 1) - (offset-1);
    }
    pass[i] = seed[pos-1];
  }
  pass[len] = '\0';
}



int main() {
  ll start;
  ll len;
  while (fgets(line, sizeof(line), stdin)) {
      if (sscanf(line, "Seed: %s", seed) == 1) {
        printf("seed: %s\n", seed);
      } else if (sscanf(line, "Password start: %lld", &start) == 1) {
        printf("start: %lld\n", start);
      } else if (sscanf(line, "Password length: %lld", &len) == 1) {
        printf("len: %lld\n", len);
      }
  }
  start+=100000000000000LL;

  int n = strlen(seed);

  int i = 0;

  /*while (strlen(seed) <= start+len) {
    for (int j = (i+i); j >= i; j--) {
      seed[n] = seed[j];
      n++;
    }
    i++;

    printf("new string: %s\n", seed);
  }

  start--;
  for (int i = 0; i < len; i++) {
    printf("%c", seed[start+i]);
  }
  puts("");*/
  char pass[n+5];

  solve(seed, start, len, pass);

  printf("%s\n", pass);

  

  return 0;
}
