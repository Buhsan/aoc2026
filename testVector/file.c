#include <cplib.h>
#include <stdio.h>

defVector(int, intVector)

int main() {
  int n;
  scanf("%d", &n);

  intVector v = {0};
  for (int i = 0; i < n; i++) {
    int a;
    scanf("%d", &a);
    intVector_push_back(&v, a);
  }

  for (int i = 0; i < n; i++) {
    printf("%d ", v.data[i]);
  }
  puts("");

  intVector_free(&v);
  return 0;
}
