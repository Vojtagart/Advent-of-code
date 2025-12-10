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


ll solve_one(string s, int k) {
  int n = s.size();
  ll ans = 0;
  int l = 0;
  for (int r = n - k + 1; r <= n; r++) {
    int mx = 0, mxidx = -1;
    for (int i = l; i < r; i++) {
      if (s[i] - '0' > mx) {
        mx = s[i] - '0';
        mxidx = i;
      }
    }
    ans *= 10;
    ans += mx;
    l = mxidx + 1;
  }
  return ans;
}

void solve1() {
  string s;
  ll ans = 0;
  while (cin >> s) {
    ans += solve_one(s, 2);
  }
  cout << ans << endl;
}

void solve2() {
  string s;
  ll ans = 0;
  while (cin >> s) {
    ans += solve_one(s, 12);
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