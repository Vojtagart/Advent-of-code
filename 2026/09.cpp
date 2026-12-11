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

map<char, ll> COST = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13},
    {'.', 0},
    {'#', 0}
};

vi DIRS; // up, down, left, right

map<char, uint32_t> DIR = { // right left down up
    {'|', 0b0011},
    {'-', 0b1100},
    {'F', 0b1010},
    {'7', 0b0110},
    {'L', 0b1001},
    {'J', 0b0101},
    {'.', 0b1111},
    {'#', 0b0000}
};
map<uint32_t, char> REV_DIR;

string grid;
int n = 0, m = -1, nn = 0;

int to_pos(int x, int y) {
    assert(x >= 1 && x <= n && y >= 1 && y <= m);
    return x * (m + 2) + y;
}

ll get_cost(ll x, ll y) {
    char t = grid[to_pos(x, y)];
    return COST[t] * (x + 1000 * (y - 1));
}

void print_grind() {
    for (int i = 1; i <= n; i++) {
        cout << grid.substr(to_pos(i, 1), m) << endl;
    }
    cout << endl;
}

void load() {
    string s;
    while (cin >> s) {
        assert(m == -1 || m == int(s.size()));
        m = s.size();
        if (grid.empty()) grid = string(m + 2, '#');
        grid.push_back('#');
        grid += s;
        grid.push_back('#');
        n++;
    }
    grid += string(m + 2, '#');
    nn = (m + 2) * (n + 2);
}

vi P, SZ, st;
vector<uint32_t> MASK;
vector<vi> DOTS;

void init() {
    P.resize(nn);
    iota(P.begin(), P.end(), 0);
    SZ.assign(nn, 0);
    MASK.assign(nn, 0b1111);
    DIRS = {-m - 2, m + 2, -1, 1};
    for (auto [k, v] : DIR) REV_DIR[v] = k;
    DOTS.assign(nn, {});
    for (int v = 0; v < nn; v++) {
        if (grid[v] == '.')
            DOTS[v] = {v};
    }
}

int find_dsu(int v) {
    if (P[v] == v) return v;
    return P[v] = find_dsu(P[v]);
}

void merge_dsu(int x, int y) {
    int px = find_dsu(x);
    int py = find_dsu(y);
    if (px != py) {
        if (SZ[px] < SZ[py]) swap(px, py);
        P[py] = px;
        SZ[px] = max(SZ[px], SZ[py] + 1);
        auto d1 = DOTS[px];
        auto d2 = DOTS[py];
        DOTS[px].clear();
        for (auto x : d1) {
            if (grid[x] == '.') DOTS[px].push_back(x);
        }
        for (auto x : d2) {
            if (grid[x] == '.') DOTS[px].push_back(x);
        }
    }
}

uint32_t get_dirs(int pos) {
    uint32_t all = 0, pipe = 0;
    for (int i = 0; i < 4; i++) {
        int dir = DIRS[i];
        int revi = i ^ 1;
        char sym = grid[pos + dir];
        if ((DIR[sym] >> revi) & 1) {
            all |= (1 << i);
            if (sym != '.') pipe |= (1 << i);
        }
    }
    if (popcount(pipe) == 2) return pipe;
    return all;
}

uint32_t clear_bit(uint32_t x, uint32_t k) {
    return x & ~(1 << k);
}

void place(int pos, char pipe) {
    grid[pos] = pipe;
    auto dir = DIR[pipe];
    for (int i = 0; i < 4; i++) {
        int npos = pos + DIRS[i];
        if (((dir >> i) & 1) && grid[npos] != '#') {
            merge_dsu(pos, npos);
        }
    }
    int root = find_dsu(pos);
    for (auto dot : DOTS[root]) {
        if (grid[dot] != '.') continue;
        for (int i = 0; i < 4; i++) {
            int npos = dot + DIRS[i];
            if (grid[npos] == '.' && find_dsu(npos) == root && ((MASK[dot] >> i) & 1)) {
                MASK[dot] = clear_bit(MASK[dot], i);
                MASK[npos] = clear_bit(MASK[npos], i ^ 1);
                st.push_back(dot);
                st.push_back(npos);
            }
        }
    }
}

ll cost_grid() {
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            ans += get_cost(i, j);
        }
    }
    return ans;
}

ll solve(bool use_mask = false) {
    st.clear();
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int pos = to_pos(i, j);
            if (grid[pos] == '.') st.push_back(pos);
            else if (grid[pos] != '#') place(pos, grid[pos]);
        }
    }
    while (!st.empty()) {
        auto pos = st.back();
        st.pop_back();
        if (grid[pos] != '.') continue;

        auto dirs = get_dirs(pos);
        assert(popcount(dirs) > 1);
        if (use_mask) dirs &= MASK[pos];
        if (popcount(dirs) == 2) {
            assert(REV_DIR.contains(dirs));
            place(pos, REV_DIR[dirs]);
            for (int i = 0; i < 4; i++) st.push_back(pos + DIRS[i]);
        }
    }
    return cost_grid();
}

void solve1() {
    cout << solve() << endl;
}

void solve2() {
    solve(true);
    cout << solve() << endl;
}
 
int32_t main() {
    cin.sync_with_stdio(false);
    cin.tie(0);
    load();
    init();
    solve1();
    solve2();
    return EXIT_SUCCESS;
}