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


struct Point {
  int x, y, z;
};

ll dist(const Point & a, const Point & b) {
  return ll(a.x-b.x)*(a.x-b.x) + ll(a.y-b.y)*(a.y-b.y) + ll(a.z-b.z)*(a.z-b.z);
}

vector<Point> load() {
  int x, y, z;
  char c;
  vector<Point> ret;
  while (cin >> x >> c >> y >> c >> z) {
    ret.emplace_back(x, y, z);
  }
  return ret;
}

vi dsu, sz;

void init_dsu(int n) {
  dsu.resize(n);
  sz.assign(n, 1);
  iota(dsu.begin(), dsu.end(), 0);
}

int find(int v) {
  if (dsu[v] == v) return v;
  return dsu[v] = find(dsu[v]);
}

bool merge(int x, int y) {
  int px = find(x);
  int py = find(y);
  if (px == py) return false;
  if (sz[px] < sz[py]) swap(px, py);
  dsu[py] = px;
  sz[px] += sz[py];
  return true;
}

void solve1() {
  const int ITERS = 1000;
  auto a = load();
  int n = a.size();
  vector<pii> e;
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++)
      e.emplace_back(i, j);
  }
  sort(e.begin(), e.end(), [&](pii x, pii y){
    return dist(a[x.first], a[x.second]) < dist(a[y.first], a[y.second]);
  });
  init_dsu(n);
  for (int i = 0; i < ITERS; i++) {
    auto [x, y] = e[i];
    merge(x, y); 
  }
  vi szs;
  for (int i = 0; i < n; i++) {
    if (dsu[i] == i) szs.push_back(sz[i]);
  }
  sort(szs.rbegin(), szs.rend());
  ll ans = ll(szs[0]) * szs[1] * szs[2];
  cout << ans << endl;
}

void solve2() {
  auto a = load();
  int n = a.size();
  vector<pii> e;
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++)
      e.emplace_back(i, j);
  }
  sort(e.begin(), e.end(), [&](pii x, pii y){
    return dist(a[x.first], a[x.second]) < dist(a[y.first], a[y.second]);
  });
  init_dsu(n);
  int comps = n, i = 0;
  for (; comps > 1; i++) {
    auto [x, y] = e[i];
    if (merge(x, y) && --comps == 1) {
      cout << ll(a[x].x) * a[y].x << endl;
      break;
    }
  }
}
 
int32_t main() {
  cin.sync_with_stdio(false);
  cin.tie(0);
  // solve1();
  solve2();
  return EXIT_SUCCESS;
}