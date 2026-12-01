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
#define EPS 1e-9
#define endl '\n'

constexpr int MAXN = 2000;
constexpr int MAX_ANS = 60;
const ll INF = 1e+9;
const ll MOD = 1e+9 + 7;
#define ONE_T 1

vector<pair<int, string>> a;

void load() {
    map<string, int> mp;
    string s;
    while (cin >> s) {
        mp[s]++;
    }
    for (auto [k, v] : mp) {
        a.emplace_back(v, k);
    }
    sort(a.begin(), a.end());
}

void solve1() {
    ll ans = 1;
    for (size_t i = 0; i < 3; i++) {
        string s = a[a.size() - i - 1].second;
        ll id = stoi(s);
        ans *= id;
    }
    cout << ans << endl;
}

void solve2() {
    ll ans = 1;
    for (size_t i = 0; i < 3; i++) {
        string s = a[i].second;
        ll id = stoi(s);
        ans *= id;
    }
    cout << ans << endl;
}
 
int32_t main() {
    cin.sync_with_stdio(false);
    cin.tie(0);
    load();
    solve1();
    solve2();
    return EXIT_SUCCESS;
}