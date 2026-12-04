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

constexpr int MAXN = 2000;
constexpr int MAX_ANS = 60;
const ll INF = 1e+9;
const ll MOD = 1e+9 + 7;

vector<string> a;

void load() {
    string s;
    while (cin >> s) {
        a.push_back(s);
    }
}

bool is_ok(string& pat, const string& s) {
    for (size_t i = 0; i < s.size(); i++) {
        int pp = (i % pat.size());
        if (pat[pp] == '?' && s[i] == '?') continue;
        if (pat[pp] == '?')
            pat[pp] = s[i];
        if (s[i] != '?' && pat[pp] != s[i])
            return false;
    }
    return true;
}

int solve_one(const string& s) {
    for (size_t l = 1; l <= s.size(); l++) {
        string pat = s.substr(0, l);
        if (is_ok(pat, s)) {
            return l;
        }
    }
    assert(false);
    return -1;
}

void solve1() {
    int ans = 0;
    for (const auto& s : a) {
        ans += solve_one(s);
    }
    cout << ans << endl;
}

void solve2() {
    string s;
    for (const auto& ss : a) {
        s += ss;
    }
    cout << solve_one(s) << endl;
}
 
int32_t main() {
    cin.sync_with_stdio(false);
    cin.tie(0);
    load();
    solve1();
    solve2();
    return EXIT_SUCCESS;
}