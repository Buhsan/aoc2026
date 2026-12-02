#include <stdio.h>
#include <cplib.h>

#define MAXN 1000

typedef long long ll;

static inline uint64_t ll_hash(ll x) {return hash_u64((uint64_t)x);}
static inline uint64_t ll_eq(ll a, ll b) {return a == b;}

typedef struct {
  ll key;
  ll val;
} Pair;

defHashMap(ll, ll, map, ll_hash, ll_eq)
defVector(Pair, vp);

int cmp(const void* a, const void* b) {
  const Pair* p1 = (const Pair*)a;
  const Pair* p2 = (const Pair*)b;
  if (p1->val > p2->val) return -1;
  if (p1->val < p2->val) return 1;
  return 0;
}

int main() {
  map freq = {0};
  ll n;
  while (scanf("%lld", &n) == 1) {
    ll* val = map_get(&freq, n);
    if (val) {
      (*val)++;
    } else {
      map_put(&freq, n, 1);
    }
  }

  vp v = {0};
  for (int i = 0; i < freq.cap; i++) {
    if (freq.entries[i].state == 1) {
      vp_push_back(&v, (Pair){freq.entries[i].key, freq.entries[i].val});
    }
  }

  qsort(v.data, v.size, sizeof(Pair), cmp);
  ll res = 1;

  for (int i = 0; i < 3; i++) {
    printf("num: %lld\n", v.data[i].key);
    res *= v.data[i].key;
  }
  
  printf("%lld\n", res);


  return 0;
}
