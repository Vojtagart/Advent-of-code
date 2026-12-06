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

map<int, vi> adj;
map<int, pii> coords;
vector<vi> grid;
int n;

void add_light(int l, int x, int y) {
    assert(grid[x][y] == -1);
    coords[l] = {x, y};
    grid[x][y] = l;
}

bool is_in(const vi& v, int x) {
    return find(v.begin(), v.end(), x) != v.end();
}

bool lu_ok(int x, int y, const vi& neigh) {
    return (x == 0 || is_in(neigh, grid[x - 1][y])) && (y == 0 || is_in(neigh, grid[x][y - 1]));
}

bool try_place(int v, int x, int y) {
    if (!(0 <= x && x < n && 0 <= y && y < n) || grid[x][y] != -1)
        return false;
    auto& neigh = adj[v];
    if ((x == 0 && neigh.size() == 4) || !lu_ok(x, y, neigh))
        return false;
    add_light(v, x, y);
    return true;
}

void create_grid() {
    n = sqrt(adj.size());
    assert(n * n == adj.size());
    grid.assign(n, vi(n, -1));

    int corner = -1;
    for (const auto& [k, v] : adj) {
        if (v.size() == 2)
            corner = k;
    }

    add_light(corner, 0, 0);
    queue<int> q;
    q.push(corner);
    
    while (!q.empty()) {
        auto v = q.front();
        q.pop();

        int x = coords[v].first;
        int y = coords[v].second;

        for (auto u : adj[v]) {
            if (coords.contains(u)) continue;
            for (auto [dx, dy] : vii{{0, 1}, {1, 0}, {-1, 0}, {0, -1}}) {
                if (try_place(u, x + dx, y + dy)) {
                    q.push(u);
                    break;
                }
            }
        }
    }
}

void load() {
    string s;
    while (cin >> s) {
        istringstream iss(s);
        int x, y;
        iss >> x;
        char c;
        while (iss >> c >> y) {
            adj[x].push_back(y);
            adj[y].push_back(x);
        }
    }
}

void solve1() {
    cout << grid[n / 2][n / 2] << endl;
}

pii rotate(int x, int y) {
    return {y, n - x - 1};
}

pii mirror_x(int x, int y) {
    return {x, n - y - 1};
}

pii mirror_y(int x, int y) {
    return {n - x - 1, y};
}

void solve2() {
    vii goal = {{47, 30}, {29, 59}, {56, 35}};
    vii now = {coords[1], coords[2], coords[3], coords[2026]};
    
    for (int i = 0; i < 4; i++) {
        for (auto& x : now) x = rotate(x.first, x.second);
        for (int j = 0; j < 2; j++) {
            for (auto& x : now) x = mirror_x(x.first, x.second);
            for (int k = 0; k < 2; k++) {
                for (auto& x : now) x = mirror_y(x.first, x.second);

                int dx = goal[0].first - now[0].first;
                int dy = goal[0].second - now[0].second;
                
                if (now[1].first + dx == goal[1].first && now[1].second + dy == goal[1].second &&
                    now[2].first + dx == goal[2].first && now[2].second + dy == goal[2].second) {
                    cout << now[3].first + dx << ',' << now[3].second + dy << '\n';
                    return;
                }
            }
        }
    }
    assert(false);
}
 
int32_t main() {
    cin.sync_with_stdio(false);
    cin.tie(0);
    load();
    create_grid();
    solve1();
    solve2();
    return EXIT_SUCCESS;
}