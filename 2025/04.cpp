#include <bits/stdc++.h>
using namespace std;
//#define int long long
using ll  = long long;
using ld  = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi  = vector<int>;
using vl  = vector<ll>;
using vii = vector<pii>;
using vll = vector<pll>;
const ll INF = 1e+9;

vector<string> load() {
  vector<string> ret;
  string s;
  while (cin >> s) {
    ret.push_back(s);
  }
  return ret;
}

void solve1() {
  auto a = load();
  int ans = 0, n = a.size(), m = a[0].size();
  vii DIR = {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (a[i][j] != '@') continue;
      int cnt = 0;
      for (auto [xs, ys] : DIR) {
        int x = i + xs, y = j + ys;
        if (x < 0 || x >= n || y < 0 || y >= m) continue;
        if (a[x][y] == '@') cnt++;
      }
      if (cnt <= 3) ans++;
    }
  }
  cout << ans << endl;
}

void solve2() {
  auto a = load();
  int ans = 0, n = a.size(), m = a[0].size();
  vector<vi> cnts(n, vi(m));
  stack<pii> st;
  vii DIR = {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (a[i][j] != '@') continue;
      int cnt = 0;
      for (auto [xs, ys] : DIR) {
        int x = i + xs, y = j + ys;
        if (x < 0 || x >= n || y < 0 || y >= m) continue;
        if (a[x][y] == '@') cnt++;
      }
      cnts[i][j] = cnt;
      if (cnt <= 3) st.push({i, j});
    }
  }
  while (!st.empty()) {
    auto [x, y] = st.top();
    st.pop();
    ans++;
    for (auto [xs, ys] : DIR) {
      int xx = x + xs, yy = y + ys;
      if (xx < 0 || xx >= n || yy < 0 || yy >= m) continue;
      if (--cnts[xx][yy] == 3) st.push({xx, yy});
    }
  }
  cout << ans << endl;
}
 
int32_t main() {
  cin.sync_with_stdio(false);
  cin.tie(0);
  // solve1();
  solve2();
  return EXIT_SUCCESS;
}