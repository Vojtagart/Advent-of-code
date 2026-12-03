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

vector<string> a;

void load() {
    string s;
    while (cin >> s) {
        a.push_back(s);
    }
}

bool is_tree(int i, int j) {
    return i >= 0 && i < int(a.size()) && j >= 0 && j < int(a[0].size()) && a[i][j] == '#';
}


void solve1() {
    int cnt = 0;
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < a[0].size(); j++) {
            if (a[i][j] != '#') continue;
            for (size_t k = 1; j + k < a[0].size() && i + k < a.size(); k++) {
                if (is_tree(i, j + k) && is_tree(i + k, j) && is_tree(i + k, j + k))
                    cnt++;
            }
        }
    }
    cout << cnt << endl;
}

void solve2() {
    int cnt = 0;
    vector<pair<int, int>> trees;
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < a[0].size(); j++) {
            if (a[i][j] == '#') trees.emplace_back(i, j);
        }
    }
    for (size_t i = 0; i < trees.size(); i++) {
        for (size_t j = i + 1; j < trees.size(); j++) {
            auto [i1, j1] = trees[i];
            auto [i2, j2] = trees[j];
            auto di = i2 - i1;
            auto dj = j2 - j1;
            for (auto [vi, vj] : {pii{dj, -di}, pii{-dj, di}}) {
                if (is_tree(i1 + vi, j1 + vj) && is_tree(i2 + vi, j2 + vj))
                    cnt++;
            }
        }
    }
    assert(cnt % 4 == 0);
    cout << cnt / 4 << endl;
}
 
int32_t main() {
    cin.sync_with_stdio(false);
    cin.tie(0);
    load();
    solve1();
    solve2();
    return EXIT_SUCCESS;
}