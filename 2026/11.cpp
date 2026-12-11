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

struct Elem {
    ll m, v, cv{0};
    int cond{0}; // 0 = nothing, 1 = less, 2 = greater
    bool cond_ok(ll val) const {
        return cond == 0 || (cond == 1 ? val < cv : val > cv);
    }
    ll perform(ll val) const {
        if (cond_ok(val)) return m * val + v;
        return val;
    }
};

vector<Elem> in;

void load() {
    string s;
    while (getline(cin, s)) {
        istringstream iss{s};
        string ss[9];
        for (int i = 0; i < 9; i++) iss >> ss[i];
        Elem cur;
        if (ss[2] == "acc") {
            cur.m = 1;
            cur.v = stoll(ss[4]);
        } else {
            cur.m = -1;
            cur.v = stoll(ss[2]);
        }
        if (iss) {
            cur.cond = (ss[7] == "<" ? 1 : 2);
            cur.cv = stoll(ss[8]);
        }
        in.push_back(cur);
    }
}

void solve1() {
    ll val = 2026;
    for (const auto& x : in) {
        val = x.perform(val);
    }
    cout << val << endl;
}

struct Range {
    ll fr, to, w;
    Range trasnform(const Elem& tr) const {
        ll nfr = tr.perform(fr);
        ll nto = tr.perform(to);
        return {min(nfr, nto), max(nfr, nto), w};
    }
    bool is_valid() const {
        return fr <= to;
    }
};

void solve2() {
    vector<Range> a, b;
    ll mx = 1e15;
    a.emplace_back(-mx, mx, 1);

    for (const auto& x : in) {
        for (const auto& r : a) {
            if (x.cond == 0) b.push_back(r.trasnform(x));
            else {
                ll mid = (x.cond == 1 ? x.cv - 1 : x.cv);
                Range r1{r.fr, min(r.to, mid), r.w};
                Range r2{max(r.fr, mid + 1), r.to, r.w};
                if (r1.is_valid()) b.push_back(r1.trasnform(x));
                if (r2.is_valid()) b.push_back(r2.trasnform(x));
            }
        }
        map<ll, ll> vals;
        for (const auto& r : b) {
            vals[r.fr] += r.w;
            vals[r.to + 1] -= r.w;
        }
        a.clear();
        ll curw = 0, prev;
        bool skip = true;
        for (auto [k, v] : vals) {
            if (!skip) {
                if (v == 0) continue;
                else a.emplace_back(prev, k - 1, curw);
            }
            prev = k;
            skip = false;
            curw += v;
        }
        b.clear();
    }

    ll ans = 0;
    for (const auto& r : a) {
        if (r.fr <= 2026 && 2026 <= r.to) ans += r.w;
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