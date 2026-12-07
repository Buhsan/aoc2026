#include <cplib.h>
#include <stdio.h>
#include <limits.h>

#define MAXN 100005
#define MAXVAL 1000000

typedef long long ll;

char line[MAXN];
int N = 0;

int dirs[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}};
//int dirs[8][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {-1, -1}, {-1, 1}, {1, -1}};

//bool visited[MAXVAL];

defQueue(ll, queue)
defVector(ll, vector)
vector adj[MAXN];

ll dist[MAXVAL];


static inline uint64_t hash_str(const char *s) {
  return hash_bytes(s, strlen(s));
}
static inline bool eq_str(const char *a, const char *b) {
  return strcmp(a, b) == 0;
}

defHashMap(const char *, int, strMap, hash_str, eq_str)
strMap nameToId= {0};

bool visited[MAXN];

typedef struct {
  ll x, y;
  bool flag; // true: true coords; false: relative coords of some other node
} Pair;

typedef struct {
  char name[64];
  Pair pos;
  int type; //0: none, 1: at, 2: rel, 3:between
  ll dx, dy; // for rel
  ll p1, p2; //parents for rel or between
} Node;

Node nodes[MAXN];


bool bfs(ll start, ll target) {
  queue q = {0};
  queue_push(&q, start);
  visited[start] = true;

  while (!queue_isEmpty(&q)) {
    ll u = queue_pop(&q);

    if (u == target) {
      queue_free(&q);
      return true;
    }

    for (int i = 0; i < adj[u].size; i++) {
      ll v = adj[u].data[i];
      if (nodes[v].pos.flag) continue;

      if (nodes[v].type == 2) {
        ll p1 = nodes[v].p1;
        if (nodes[p1].pos.flag) {
          nodes[v].pos = (Pair){nodes[p1].pos.x + nodes[v].dx, nodes[p1].pos.y + nodes[v].dy};
          nodes[v].pos.flag = true;
          visited[v] = true;
          queue_push(&q, v);
        }
      } else if (nodes[v].type == 3) {
        ll p1 = nodes[v].p1;
        ll p2 = nodes[v].p2;
        if (nodes[p1].pos.flag && nodes[p2].pos.flag) {
          nodes[v].pos = (Pair){(nodes[p1].pos.x + nodes[p2].pos.x) / 2, (nodes[p1].pos.y + nodes[p2].pos.y) / 2};
          nodes[v].pos.flag = true;
          visited[v] = true;
          queue_push(&q, v);
        }
      }
    }
  }
  queue_free(&q);
  return false;
}

int getId(const char *name) {
  int* found = strMap_get(&nameToId, name);
  if (found) return *found;

  int id = N++;
  strcpy(nodes[id].name, name);
  nodes[id].pos.flag = false;
  nodes[id].type = 0;
  strMap_put(&nameToId, nodes[id].name, id);
  return id;
}


int main() {
  char n1[64], n2[64], n3[64];
  ll x, y;

  while (fgets(line, sizeof(line), stdin)) {
    if (sscanf(line, "%63s is at %lld,%lld", n1, &x, &y) == 3) {
      int u = getId(n1);
      nodes[u].type = 1;
      nodes[u].pos.x = x;
      nodes[u].pos.y = y;
      nodes[u].pos.flag = true;
    } else if (sscanf(line, "%63s is between %63s and %63s", n1, n2, n3) == 3) {
      int u = getId(n1);
      int p1 = getId(n2);
      int p2 = getId(n3);
      nodes[u].type = 3; //between
      nodes[u].p1 = p1;
      nodes[u].p2 = p2;
      vector_push_back(&adj[p1], u);
      vector_push_back(&adj[p2], u);
    } else if (sscanf(line, "%63s is %lld,%lld from %63s", n1, &x, &y, n2) == 4) {
      int u = getId(n1);
      int p1 = getId(n2);
      nodes[u].type = 2; //rel
      nodes[u].dx = x;
      nodes[u].dy = y;
      nodes[u].p1 = p1;
      vector_push_back(&adj[p1], u);
    }
  }

  int shovel = getId("SHOVEL");
  for (int i = 0; i < N; i++) {
    if (nodes[i].type == 1 && !visited[i]) {
      if (bfs(i, shovel)) break;
    }
  }

  if (nodes[shovel].pos.flag) {
    printf("%lld,%lld\n", nodes[shovel].pos.x, nodes[shovel].pos.y);
  } else {
    puts("HAPPY XMAS");
  }


  strMap_free(&nameToId);
  for (int i = 0; i < N; i++) {
    vector_free(&adj[i]);
  }
  return 0;
}
