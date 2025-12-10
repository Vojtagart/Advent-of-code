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


void solve1() {
  int cur = 50, ans = 0;
  const int M = 100;
  int val; char dir;
  while (cin >> dir >> val) {
    if (dir == 'L') cur = (cur - val + M) % M;
    else cur = (cur + val) % M;
    if (cur == 0) ans++;
  }
  cout << ans << endl;
}

void solve2() {
  int cur = 50, ans = 0;
  const int M = 100;
  int val; char dir;
  while (cin >> dir >> val) {
    ans += val / M;
    val %= M;
    if (dir == 'L') {
      if (cur - val <= 0 && cur != 0) ans++;
      cur = (cur - val + M) % M;
    } else {
      if (cur + val >= M) ans++;
      cur = (cur + val) % M;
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