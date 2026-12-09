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
#define ONE_T 1

string in;
ll st, len;

void load() {
    string s;
    cin >> s >> in;
    cin >> s >> s >> st;
    cin >> s >> s >> len;
}

void transform(string& s, ll iter) {
    for (ll i = 2 * iter - 2; i >= iter - 1; i--) {
        s.push_back(s[i]);
    }
}

void solve1() {
    string s{in};
    for (ll it = 1; ll(s.size()) < st + len - 1; it++) {
        transform(s, it);
    }
    cout << s.substr(st - 1, len) << endl;
}

void solve2() {
    ll new_st = st + 100'000'000'000'000;
    ll to = 3 * sqrtl(new_st + len);
    string s{in};
    for (ll it = 1; ll(s.size()) < to; it++) {
        transform(s, it);
    }
    ll cur_len = in.size();
    ll it = 0;
    while (cur_len < new_st) {
        it++;
        cur_len += it;
    }
    assert(2 * it <= ll(s.size()));
    ll prev_len = cur_len - it;
    ll ofs = new_st - prev_len;
    for (int i = 0; i < len; i++) {
        cout << s[2 * it - 1 - ofs - i];
    }
    cout << endl;
}
 
int32_t main() {
    cin.sync_with_stdio(false);
    cin.tie(0);
    load();
    solve1();
    solve2();
    return EXIT_SUCCESS;
}