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
  vector<vl> a;
  string s;
  while (true) {
    getline(cin, s);
    a.push_back({});
    istringstream iss(s);
    ll x;
    while (iss >> x)
      a.back().push_back(x);
    if (a.back().size() == 0) {
      a.pop_back();
      break;
    }
  }
  vector<char> ops;
  char c;
  istringstream iss(s);
  while (iss >> c)
    ops.push_back(c);
  
  ll ans = 0;
  int n = a.size(), m = a[0].size();
  for (int j = 0; j < m; j++) {
    ll cur = (ops[j] == '+' ? 0 : 1);
    for (int i = 0; i < n; i++) {
      ll v = a[i][j];
      if (ops[j] == '+') cur += v;
      else cur *= v;
    }
    ans += cur;
  }
  cout << ans << endl;
}

void solve2() {
  vector<string> a;
  string s;
  getline(cin, s);
  while (s[0] != '+' && s[0] != '*') {
    s.pop_back();
    a.push_back(s);
    getline(cin, s);
  }
  vector<char> ops;
  char c;
  istringstream iss(s);
  while (iss >> c)
    ops.push_back(c);
  ll ans = 0;
  int n = a.size(), m = ops.size();

  int ptr = 0;
  for (int j = 0; j < m; j++) {
    ll cur = (ops[j] == '+' ? 0 : 1);
    while (true) {
      ll num = 0;
      int cnt = 0;
      for (int i = 0; i < n; i++) {
        if (ptr >= a[i].size() || a[i][ptr] == ' ') continue;
        num *= 10;
        num += a[i][ptr] - '0';
        ++cnt;
      }
      ++ptr;
      if (cnt == 0) break;
      if (ops[j] == '+') cur += num;
      else cur *= num;
    }
    ans += cur;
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