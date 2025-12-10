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
  string s;
  vector<string> ret;
  while (cin >> s) {
    ret.push_back(s);
  }
  ret.push_back(string(s.size(), '.'));
  return ret;
}

void solve1() {
  auto a = load();
  int n = a.size(), m = a[0].size();
  int ans = 0;
  for (int i = 1; i < n; i++) {
    for (int j = 0; j < m; j++) {
      char c = a[i][j], cp = a[i - 1][j];
      if (c == '.' && (cp == 'S' || cp == '|')) a[i][j] = '|';
      if (c == '^' && (cp == 'S' || cp == '|')) {
        ans++;
        if (j > 0 && a[i][j - 1] == '.') a[i][j - 1] = '|';
        if (j < m - 1 && a[i][j + 1] == '.') a[i][j + 1] = '|'; 
      }
    }
  }
  cout << ans << endl;
}

void solve2() {
  auto a = load();
  int n = a.size(), m = a[0].size();
  vector<vl> dp(n, vl(m, 1));
  for (int i = n - 2; i >= 0; i--) {
    for (int j = 0; j < m; j++) {
      char c = a[i][j];
      if (c == '.' || c == 'S') dp[i][j] = dp[i + 1][j];
      else dp[i][j] = (j == 0 ? 0 : dp[i + 1][j - 1]) + (j == n - 1 ? 0 : dp[i + 1][j + 1]);
    }
  }
  auto it = a[0].find('S');
  cout << dp[0][it] << endl;
}
 
int32_t main() {
  cin.sync_with_stdio(false);
  cin.tie(0);
  // solve1();
  solve2();
  return EXIT_SUCCESS;
}