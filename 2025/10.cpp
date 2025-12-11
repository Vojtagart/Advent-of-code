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


bool load_one(vector<bool> & light, vector<vi> & butts, vi & volts) {
  string s;
  if (!(cin >> s)) return false;
  light.clear();
  for (int i = 1; i < s.size() - 1; i++)
    light.push_back(s[i] == '#');
  butts.clear();
  int x;
  char c;
  while (cin >> s && s[0] == '(') {
    istringstream iss(s);
    vi cur;
    while (iss >> c >> x)
      cur.push_back(x);
    butts.push_back(cur);
  }
  volts.clear();
  istringstream iss(s);
  while (iss >> c >> x)
    volts.push_back(x);
  return true;
}

ll solve1_one(vector<bool> & light, vector<vi> & butts) {
  vector<bool> st(light.size(), false);
  queue<vector<bool>> q;
  q.push(st);
  map<vector<bool>, int> d;
  d[st] = 0;
  while (!q.empty()) {
    auto v = q.front();
    q.pop();
    int dd = d[v];
    for (auto b : butts) {
      vector<bool> x(v);
      for (auto i : b)
        x[i] = 1 - x[i];
      if (d.count(x) == 0) {
        if (x == light) return dd + 1;
        d[x] = dd + 1;
        q.push(x);
      }
    }
  }
  return -1'000'000'000;
}

void solve1() {
  vector<bool> light;
  vector<vi> butts;
  vi volts;
  ll ans = 0;
  while (load_one(light, butts, volts))
    ans += solve1_one(light, butts);
  cout << ans << endl;
}

void solve2() {
    
}
 
int32_t main() {
  cin.sync_with_stdio(false);
  cin.tie(0);
  solve1();
  // solve2();
  return EXIT_SUCCESS;
}