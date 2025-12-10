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


vl load() {
  ll x, y;
  char c;
  vl ret;
  cin >> x >> c >> y;
  ret.push_back(x);
  ret.push_back(y);
  while (cin >> c >> x >> c >> y) {
    ret.push_back(x);
    ret.push_back(y);
  }
  return ret;
}

void solve1() {
  auto a = load();
  sort(a.begin(), a.end());
  ll ans = 0;
  ll sq = sqrt(a.back());
  for (ll i = 1; i <= sq; i++) {
    ll len = log10(i) + 1;
    ll x = pow(10, len) * i + i;
    auto it = lower_bound(a.begin(), a.end(), x);
    // Value found or pointing to the right side of interval = value is inside the interval
    if (x == *it || (it - a.begin()) % 2) ans += x;
  }
  cout << ans << endl;
}

void solve2() {
  auto a = load();
  sort(a.begin(), a.end());
  ll ans = 0;
  ll sq = sqrt(a.back());
  set<ll> s;
  for (ll i = 1; i <= sq; i++) {
    ll len = log10(i) + 1;
    ll ten = pow(10, len);
    ll x = ten * i + i;
    while (x <= a.back()) {
      auto it = lower_bound(a.begin(), a.end(), x);
      // Value found or pointing to the right side of interval = value is inside the interval
      if (x == *it || (it - a.begin()) % 2) s.insert(x);
      x = x * ten + i;
    }
  }
  for (auto x : s)
    ans += x;
  cout << ans << endl; 
}
 
int32_t main() {
  cin.sync_with_stdio(false);
  cin.tie(0);
  // solve1();
  solve2();
  return EXIT_SUCCESS;
}