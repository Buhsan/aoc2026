#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  map<int, int> freq;
  int n;
  while (cin >> n) {
    freq[n]++;
  }

  vector<pair<int, int>> v;
  for (auto p : freq) {
    v.push_back(p);
  }

  sort(v.begin(), v.end(),
       [](pair<int, int> a, pair<int, int> b) { return a.second < b.second; });

  ll res = 1;
  for (int i = 0; i < 3; i++) {
    cout << "vi: " << v[i].first << endl;
    res *= v[i].first;
  }

  cout << res << endl;

  return 0;
}
