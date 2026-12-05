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


struct Button {
    using Fn = function<ll(ll)>;
    Fn apply_;
    Button(string s) {
        assert(s.size() >= 3);
        s = s.substr(1, s.size() - 2);
        if (s[0] == '*') {
            ll val = stoll(s.substr(1));
            apply_ = Fn{[val](ll cur){return val * cur;}};
        } else if (s[0] == '/') {
            ll val = stoll(s.substr(1));
            apply_ = Fn{[val](ll cur){return cur / val;}};
        } else if (s == "oct") {
            apply_ = Fn{[](ll cur){
                ll p = 1, ret = 0;
                while (cur) {
                    ret += (cur % 8) * p;
                    cur /= 8;
                    p *= 10;
                }
                return ret;
            }};
        } else if (s == "bksp") {
            apply_ = Fn{[](ll cur){return cur / 10;}};
        } else if (s.find('-') != s.npos) {
            auto pos = s.find('-');
            ll val1 = stoll(s.substr(0, pos));
            ll val2 = stoll(s.substr(pos + 2));
            apply_ = Fn{[val1, val2](ll cur){
                if (cur == 0 && val1 == 0) return val2;
                ll p = 1, ret = 0;
                while (cur) {
                    ll dig = cur % 10;
                    if (dig == val1)
                        dig = val2;
                    ret += p * dig;
                    p *= 10;
                    cur /= 10;
                }
                return ret;
            }};
        } else {
            ll val = stoll(s);
            apply_ = Fn{[val](ll cur){return cur * 10 + val;}};
        }
    }
    ll apply(ll cur) const {
        return apply_(cur);
    }
};

vector<Button> buttons;

void load() {
    string s;
    while (cin >> s) {
        buttons.emplace_back(s);
    }
}

void solve1() {
    set<ll> vals{0};
    for (size_t i = 0; i < 3; i++) {
        set<ll> cur = vals;
        for (const auto& but : buttons) {
            for (auto val : vals) {
                cur.insert(but.apply(val));
            }
        }
        vals = cur;
    }
    ll ans = 0;
    for (auto val : vals) {
        ans += val;
    }
    cout << ans << endl;
}

char V[10000];

void solve2() {
    V[0] = true;
    queue<ll> q;
    q.push(0);
    ll ans = 0;
    while (!q.empty()) {
        auto val = q.front();
        q.pop();
        for (auto but : buttons) {
            auto cur = but.apply(val);
            if (cur < 10000 && !V[cur]) {
                ans += cur;
                V[cur] = true;
                q.push(cur);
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