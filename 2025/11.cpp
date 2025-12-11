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

map<string, int> mp;

vector<vi> load() {
  vector<vi> ret;
  string line;
  int idx = 0;
  while (getline(cin, line)) {
    istringstream iss(line);
    string s;
    iss >> s;
    s.pop_back();
    auto [it1, ok1] = mp.try_emplace(s, idx);
    if (ok1) ++idx;
    if (ret.size() <= it1->second) ret.insert(ret.end(), it1->second - ret.size() + 1, {});
    while (iss >> s) {
      auto [it2, ok2] = mp.try_emplace(s, idx);
      if (ok2) ++idx;
      ret[it1->second].push_back(it2->second);
    }
  }
  return ret;
}

vi topsort(vector<vi> & adj) {
  int n = adj.size();
  vi ret, in(n, 0);
  queue<int> q;
  for (int i = 0; i < n; i++) {
    for (auto x : adj[i])
      in[x]++;
  }
  for (int i = 0; i < n; i++) {
    if (in[i] == 0) q.push(i);
  }
  while (!q.empty()) {
    int v = q.front();
    q.pop();
    ret.push_back(v);
    for (auto x : adj[v]) {
      if (--in[x] == 0) q.push(x);
    }
  }
  return ret;
}

ll count_ways(const vector<vi> & adj, const vi & tps, int f, int t) {
  int n = mp.size();
  vl dp(n);
  dp[f] = 1;
  for (auto x : tps) {
    for (auto y : adj[x])
      dp[y] += dp[x];
  }
  return dp[t];
}

void solve1() {
  auto adj = load();
  int st = mp["you"], ed = mp["out"];
  auto tps = topsort(adj);
  cout << count_ways(adj, tps, st, ed) << endl;
}

void solve2() {
  auto adj = load();
  int svr = mp["svr"], out = mp["out"];
  int dac = mp["dac"], fft = mp["fft"];
  auto tps = topsort(adj);

  ll cnt1 = count_ways(adj, tps, dac, fft);
  if (cnt1 == 0) swap(dac, fft);
  ll ans = count_ways(adj, tps, svr, dac) * count_ways(adj, tps, dac, fft) * count_ways(adj, tps, fft, out);
  cout << ans << endl;
}
 
int32_t main() {
  cin.sync_with_stdio(false);
  cin.tie(0);
  // solve1();
  solve2();
  return EXIT_SUCCESS;
}