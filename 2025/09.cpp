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
  int x, y;
  bool operator < (const Point & o) const = default;
};

vector<Point> load() {
  int x, y;
  char c;
  vector<Point> ret;
  while (cin >> x >> c >> y) {
    ret.emplace_back(x, y);
  }
  return ret;
}

void solve1() {
  auto a = load();
  int n = a.size();
  ll ans = 1;
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      ll w = abs(a[i].x - a[j].x) + 1;
      ll h = abs(a[i].y - a[j].y) + 1;
      ans = max(h * w, ans);
    }
  }
  cout << ans << endl;
}

#define BORDER 2
#define USED_BOARDER 3
#define UNDEF -1
#define FILL 1
#define VOID 0

void solve2() {
  auto a = load();
  int n = a.size();
  vi sx, sy;
  for (auto [x, y] : a) {
    sx.push_back(x);
    sy.push_back(y);
  }
  sx.push_back(INF); sx.push_back(-INF);
  sy.push_back(INF); sy.push_back(-INF);
  a.push_back(*a.begin());
  sort(sx.begin(), sx.end());
  sort(sy.begin(), sy.end());
  sx.erase(unique(sx.begin(), sx.end()), sx.end());
  sy.erase(unique(sy.begin(), sy.end()), sy.end());
  map<int, int> xmap, ymap;
  int nx = sx.size(), ny = sy.size();
  for (int i = 0; i < nx; i++)
    xmap[sx[i]] = i;
  for (int i = 0; i < ny; i++)
    ymap[sy[i]] = i;

  vector<vector<int8_t>> board(nx, vector<int8_t>(ny, UNDEF));
  for (int i = 0; i < n; i++) {
    auto p1 = a[i], p2 = a[i + 1];
    if (p1.x == p2.x) {
      int x = xmap[p1.x];
      int l = ymap[min(p1.y, p2.y)];
      int r = ymap[max(p1.y, p2.y)];
      for (int i = l; i <= r; i++)
        board[x][i] = BORDER;
    } else {
      int y = ymap[p1.y];
      int l = xmap[min(p1.x, p2.x)];
      int r = xmap[max(p1.x, p2.x)];
      for (int i = l; i <= r; i++)
        board[i][y] = BORDER;
    }
  }

  // Filling the board as follow: every emtpy cell adjacent to outer void
  // is outer void. Then there is a border - inside it, there is filling
  // but there can again be a void "inside" the structure, so we have to
  // alternate when filling (also to handle 0 wide gaps between walls)
  vector<Point> st1, st2;
  st1.emplace_back(0, 0);
  board[0][0] = VOID;
  bool inner = false;
  vii DIR = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
  while (!st1.empty()) {
    while (!st1.empty()) {
      auto p = st1.back();
      st1.pop_back();
      for (auto [xs, ys] : DIR) {
        int x = p.x + xs, y = p.y + ys;
        if (x < 0 || x >= nx || y < 0 || y >= ny) continue;
        if (board[x][y] == UNDEF) {
          board[x][y] = inner;
          st1.emplace_back(x, y);
        } else if (board[x][y] == BORDER) {
          board[x][y] = USED_BOARDER;
          st2.emplace_back(x, y);
        }
      }
    }
    swap(st1, st2);
    inner ^= true;
  }

  vector<vi> psm(nx + 1, vi(ny + 1, 0));
  for (int i = 0; i < nx; i++) {
    for (int j = 0; j < ny; j++)
      psm[i + 1][j + 1] = (board[i][j] > 0) + psm[i][j + 1] + psm[i + 1][j] - psm[i][j];
  }
  auto count = [&](int x1, int y1, int x2, int y2){
    return psm[x2+1][y2+1] - psm[x1][y2+1] - psm[x2+1][y1] + psm[x1][y1];
  };

  ll ans = 1;
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      int x2 = xmap[max(a[i].x, a[j].x)];
      int x1 = xmap[min(a[i].x, a[j].x)];
      int y2 = ymap[max(a[i].y, a[j].y)];
      int y1 = ymap[min(a[i].y, a[j].y)];
      int cnt = count(x1, y1, x2, y2);
      int exp = (x2 - x1 + 1) * (y2 - y1 + 1);
      if (cnt == exp) {
        ll ar = ll(sx[x2] - sx[x1] + 1) * (sy[y2] - sy[y1] + 1);
        ans = max(ans, ar);
      }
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