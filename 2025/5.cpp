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
const ll INF = 1e+18;


pair<vl, vl> load() {
  vector<pair<ll, bool>> ints;
  vector<ll> qs;
  ll x, y;
  char c;
  string s;
  getline(cin, s);
  while (s.size() > 1) {
    istringstream iss(s);
    iss >> x >> c >> y;
    ints.push_back({x, false});
    ints.push_back({y, true});
    getline(cin, s);
  }
  while (cin >> x) {
    qs.push_back(x);
  }
  sort(ints.begin(), ints.end(), [](pair<ll, bool> x, pair<ll, bool> y){
    return x.first == y.first ? x.second < y.second : x.first < y.first;
  });
  vl ret;
  int open = 0;
  for (auto [x, r] : ints) {
    if (r) {
      if (--open == 0) ret.push_back(x);
    } else {
      if (++open == 1) ret.push_back(x);
    }
  }
  return {ret, qs};
}

void solve1() {
  auto [ints, qs] = load();
  ints.push_back(INF);
  ll ans = 0;
  for (auto x : qs) {
    auto it = lower_bound(ints.begin(), ints.end(), x);
    if (*it == x || (it - ints.begin()) % 2) ans++;
  }
  cout << ans << endl;
}

void solve2() {
  auto [ints, qs] = load();
  ll ans = 0;
  for (int i = 0; i < ints.size(); i += 2) {
    ans += ints[i + 1] - ints[i] + 1;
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