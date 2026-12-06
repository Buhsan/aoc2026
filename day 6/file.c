#include <cplib.h>
#include <stdio.h>
#include <limits.h>

#define MAXN 100005
#define MAXVAL 1000000

typedef long long ll;

char line[MAXN];
int N;
int M;

int dirs[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}};
//int dirs[8][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {-1, -1}, {-1, 1}, {1, -1}};

//bool visited[MAXVAL];

defQueue(ll, queue)
defVector(ll, vector)
vector adj[MAXVAL];

ll dist[MAXVAL];
ll d2[MAXVAL];
ll d3[MAXVAL];
ll dt[MAXVAL];
ll degree[MAXVAL];



void bfs(ll start, ll *dist, ll maxi) {
  for (int i = 0; i <= maxi; i++) {
    dist[i] = LLONG_MAX;
  }
  queue q = {0};
  queue_push(&q, start);
  dist[start] = 0;

  while (!queue_isEmpty(&q)) {
    ll u= queue_pop(&q);

    for (int i = 0; i < adj[u].size; i++) {
      ll v = adj[u].data[i];
      if (dist[v] > dist[u] + 1) {
        dist[v] = dist[u] + 1;
        queue_push(&q, v);
      }
    }
  }
  queue_free(&q);
}

int common(ll a, ll b, ll curr) {
  for (int i = 0; i < adj[a].size; i++) {
    ll na = adj[a].data[i];
    if (na == curr) continue;
    for (int j = 0; j < adj[b].size; j++) {
      if (adj[b].data[j] == na) return 1;
    }
  }
  return 0;
}

int main() {
  ll maxi = -1;

  while (scanf("%s", line) == 1) {
    char *tok = strtok(line, "-, \r\n");

    int i = 0;
    int u = -1;
    while (tok != NULL) {
      ll val = atoll(tok);
      val--;
      if (maxi < val) {
        maxi = val;
      }
      if (u == -1) {
        u = val;
      } else {
        vector_push_back(&adj[u], val);
        vector_push_back(&adj[val], u);
        degree[u]++;
        degree[val]++;
      }
      tok = strtok(NULL, ", \r\n");
    }
  }

  //part 1
  queue q = {0};
  for (int i = 0; i <= maxi; i++) {
    dist[i] = LLONG_MAX;
    if (degree[i] == 2 || degree[i] == 3) {
      dist[i] = 0;
      queue_push(&q, i);
    }
  }

  ll res = -1;
  while (!queue_isEmpty(&q)) {
    ll u = queue_pop(&q);
    res = u + 1;

    for (int i = 0; i < adj[u].size; i++) {
      ll v = adj[u].data[i];
      if (dist[v] > dist[u] + 1) {
        dist[v] = dist[u] + 1;
        queue_push(&q, v);
      }
    }
  }

  printf("%lld\n", res);

  //part 2
  bfs(1, d2, maxi);
  bfs(2, d3, maxi);
  bfs(2025, dt, maxi);

  ll start = 0;
  ll right = -1, left = -1, down = -1, up = -1;
  // up -1 -1
  // down 1 1
  // right 1 -1
  // left -1 +1
  for (int i = 0; i < adj[start].size; i++) {
    ll v = adj[start].data[i];
    ll s2 = d2[v] - d2[start];
    ll s3 = d3[v] - d3[start];
    if (s2 ==  1 && s3 == -1) right  = v;
    if (s2 == -1 && s3 ==  1) left  = v;
    if (s2 == -1 && s3 == -1) down = v;
    if (s2 ==  1 && s3 ==  1) up = v;
  }

  ll x = 47, y = 30;
  ll prev = start, curr = start, step = 0;

  if (right != -1 && dt[right] < dt[start]) {
    curr = right; step = 1;
  } else if (left != -1 && dt[left] < dt[start]) {
    curr = left; step = -1;
  }

  if (step != 0) {
    x += step;
    while (dt[curr] > 0) {
      ll straight = -1;
      for (int i = 0; i < adj[curr].size; i++) {
        ll v = adj[curr].data[i];
        if (v != prev && !common(prev, v, curr)) {
          straight = v;
          break;
        }
      }

      if (straight != -1 && dt[straight] < dt[curr]) {
        prev = curr;
        curr = straight;
        x += step;
      } else {
        break;
      }
    }
  }

  if (down != -1 && dt[down] < dt[start]) y += dt[curr];
  else if (up != -1 && dt[up] < dt[start]) y -= dt[curr];

  printf("%lld,%lld\n", x, y);

  for (int i = 0; i < MAXN; i++)
    vector_free(&adj[i]);
  queue_free(&q);
  return 0;
}
