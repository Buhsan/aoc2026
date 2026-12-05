#include <cplib.h>
#include <stdio.h>

#define MAXN 1005
#define MAXVAL 1000000

typedef long long ll;

char line[MAXN];
int N;
int M;

//int dirs[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}};
//int dirs[8][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0}, {1, 1}, {-1, -1}, {-1, 1}, {1, -1}};

typedef struct  {
  int type;
  int a;
  int b;
} Button;


Button buttons[100];
// 0: A
// 1: *A
// 2: /A
// 3: A->B
// 4: oct
// 5: bksp

bool visited[MAXVAL];

defQueue(ll, queue)


bool apply (ll curr, ll* res, Button* b) {
  int t = b->type;
  char num[64];
  int n = snprintf(num, sizeof(num), "%lld", curr);

  if (t == 0) {
    if (curr == 0) {
      *res = b->a;
    } else  {
      snprintf(num, sizeof(num), "%lld%d", curr, b->a);
      if (strlen(num) > 4) return false;
      *res = atoll(num);
    }
  } else if (t == 1) {
    *res = (ll)(curr * b->a);
    snprintf(num, sizeof(num), "%lld", *res);
    if (strlen(num) > 4) return false;

  } else if (t == 2) {
    *res = (ll) (curr / b->a);
    snprintf(num, sizeof(num), "%lld", *res);
    if (strlen(num) > 4) return false;
  } else if (t == 3) {
    for (int i = 0; i < n; i++) {
      if ((num[i] - '0') == b->a) {
        num[i] = b->b + '0';
      }
    }
    *res = atoll(num);
    snprintf(num, sizeof(num), "%lld", *res);
    if (strlen(num) > 4) return false;
  } else if (t == 4) {
    snprintf(num, sizeof(num), "%llo", curr);
    *res = atoll(num);
    snprintf(num, sizeof(num), "%lld", *res);
    if (strlen(num) > 4) return false;
  } else if (t == 5) {
    *res = (ll) (curr / 10);
    snprintf(num, sizeof(num), "%lld", *res);
    if (strlen(num) > 4) return false;
  }

  return true;
}

int main() {

  fgets(line, sizeof(line), stdin);

  printf("%s\n", line);


  char *tok = strtok(line, ", \r\n");
  int i = 0;
  int numButtons = 0;
  while (tok != NULL) {
    //int val = atoi(tok);
    printf("%s\n", tok);
    char *oct = "oct";
    char *bksp = "bksp";
    char *arrow = "->";
    if (strcmp(tok, oct) == 0) {
      buttons[i] = (Button){4, -1, -1};
    } else if (tok[0] == '*') {
      char *sub = tok + 1;
      buttons[i] = (Button){1, atoi(sub), -1};
    } else if (tok[0] == '/') {
      char *sub = tok + 1;
      buttons[i] = (Button){2, atoi(sub), -1};
    } else if (strcmp(tok, bksp) == 0) {
      buttons[i] = (Button){5, -1, -1};
    } else if (strstr(tok, "->")) {
      char *end;
      int a = strtol(tok, &end, 10);
      char *sub = end + 2;
      int b = atoi(sub); 
      buttons[i] = (Button){3, a, b};
    } else {
      int a = atoi(tok); 
      buttons[i] = (Button){0, a, -1};
    }
    i++;
    
    tok = strtok(NULL, ", \r\n");
  }
  numButtons = i;

  int n = 9;
  int maxPress = 3;

  queue q = {0};
  queue_push(&q, 0);
  visited[0] = true;
  ll res = 0;
  bool works = true;
  while (!queue_isEmpty(&q)) {
    ll curr = queue_pop(&q);

    for (int j = 0; j < numButtons; j++) {
      ll next = 0;
      works = apply(curr, &next, &buttons[j]);

      if (works && next >= 0 && !visited[next]) {
        visited[next] = true;
        printf("next: %lld\n", next);
        res += next;
        queue_push(&q, next);
      }
    }
  }

  printf("%lld\n", res);



  queue_free(&q);
  return 0;
}
