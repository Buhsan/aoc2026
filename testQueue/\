#include <cplib.h>
#include <stdio.h>

#define MAXN 100

defQueue(int, intQueue) defVector(int, intVector)

intVector adj[MAXN];
bool visited[MAXN];

int main() {
  int n, m;
  scanf("%d %d", &n, &m);

  for (int i = 0; i < m; i++) {
    int u, v;
    scanf("%d %d", &u, &v);
    u--, v--;
    intVector_push_back(&adj[u], v);
    intVector_push_back(&adj[v], u);
  }

  intQueue q = {0};
  intQueue_push(&q, 0);
  visited[0] = true;
  while (!intQueue_isEmpty(&q)) {
    int curr = intQueue_pop(&q);
    printf("%d -> ", curr + 1);

    for (int i = 0; i < adj[curr].size; i++) {
      int v = adj[curr].data[i];
      if (!visited[v]) {
        intQueue_push(&q, v);
        visited[v] = true;
      }
    }
  }

  for (int i = 0; i < MAXN; i++)
    intVector_free(&adj[i]);
  intQueue_free(&q);
  return 0;
}
