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

string waypoints = "roygbv";
string s;

void load() {
    cin >> s;
}

void solve1() {
    int cur = 0, ans = 0;
    for (size_t i = 0; i < s.size(); i++) {
        do {
            cur++;
            ans++;
        } while (waypoints[cur % waypoints.size()] != s[i]);
    }
    cout << ans << endl;
}

void solve2() {
    vi mp(26, -1);
    for (size_t i = 0; i < waypoints.size(); i++) {
        mp[waypoints[i] - 'a'] = i;
    }
    vi cnt(waypoints.size(), 0);
    for (auto x : s) {
        cnt[mp[x - 'a']]++;
    }
    int cur = 0, ans = 0;
    for (size_t i = 0; i < s.size(); i++) {
        for (size_t j = 0; j < waypoints.size(); j++) {
            size_t to = (waypoints.size() + cur - j) % waypoints.size();
            if (cnt[to]) {
                cnt[to]--;
                ans += waypoints.size() - j;
                cur = to;
                break;
            }
        }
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