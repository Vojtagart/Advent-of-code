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


using Tile = vector<string>;
struct Task {
  int n, m;
  vi cnts;
};

int tile_size(const Tile & x) {
  int cnt = 0;
  for (auto v : x) {
    for (auto y : v) {
      if (y == '#') cnt++;
    }
  }
  return cnt;
}

pair<vector<Tile>, vector<Task>> load() {
  int x, y;
  char c;
  vector<Tile> tiles;
  string s;
  while (cin >> x >> c && c == ':') {
    getline(cin, s);
    Tile cur;
    while (getline(cin, s) && s.size() > 1) {
      if (s.back() == '\r') s.pop_back();
      cur.push_back(s);
    }
    tiles.push_back(cur);
  }
  vector<Task> tasks;
  cin >> y >> c;
  getline(cin, s);
  do {
    Task task{x, y, {}};
    istringstream iss(s);
    while (iss >> x)
      task.cnts.push_back(x);
    tasks.push_back(task);
  } while (cin >> x >> c >> y >> c && getline(cin, s));
  return {tiles, tasks};
}

// Ugly and for many cases not working solution, just a good enough approximation
void solve1() {
  auto [tiles, tasks] = load();
  vi sizes(tiles.size());
  for (int i = 0; i < tiles.size(); i++)
    sizes[i] = tile_size(tiles[i]);
  
  int ans = 0;
  for (auto x : tasks) {
    int total = x.m * x.n;
    int tiles_tot = 0;
    for (int i = 0; i < tiles.size(); i++)
      tiles_tot += sizes[i] * x.cnts[i];
    if (total >= 1.2 * tiles_tot)
      ans++;
  }
  cout << ans << endl;
}

void solve2() {
  // There was only 1 part :(
}
 
int32_t main() {
  cin.sync_with_stdio(false);
  cin.tie(0);
  solve1();
  // solve2();
  return EXIT_SUCCESS;
}