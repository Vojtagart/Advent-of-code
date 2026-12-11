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

struct Maze {
    vector<string> grid;
    vector<pii> robots, shelters;
    size_t n, m;
};

vector<Maze> in;

void load() {
    string s;
    Maze cur;
    while (getline(cin, s)) {
        if (s.size() >= 2) {
            cur.grid.push_back(move(s));
        } else {
            in.push_back(move(cur));
            cur = Maze{};
        }
    }
    in.push_back(move(cur));
    for (auto& m : in) {
        m.n = m.grid.size();
        m.m = m.grid[0].size();
        for (size_t i = 0; i < m.n; i++) {
            for (size_t j = 0; j < m.m; j++) {
                if (m.grid[i][j] == '@') m.robots.emplace_back(i, j);
                if (m.grid[i][j] == 'S') m.shelters.emplace_back(i, j);
            }
        }
    }
}

pair<int, vector<vi>> get_distances(const Maze& maze) {
    int ret = 0;
    vector<vi> D(maze.n, vi(maze.m, -1));

    for (auto [rx, ry] : maze.shelters) {
        queue<pii> q;
        q.emplace(rx, ry);
        D[rx][ry] = 0;
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            if (maze.grid[x][y] == '@') {
                ret += D[x][y];
                break;
            }
            for (auto [dx, dy] : vii{{1, 0}, {0, 1}, {-1, 0}, {0, -1}}) {
                int xx = x + dx;
                int yy = y + dy;
                if (D[xx][yy] != -1 || maze.grid[xx][yy] == '#') continue;
                D[xx][yy] = D[x][y] + 1;
                q.emplace(xx, yy);
            }
        }
    }
    return {ret, D};
}

bool is_done(const Maze& maze, const vii& st) {
    for (auto p : st) {
        auto [x, y] = p;
        if (maze.grid[x][y] != 'S') return false;
    }
    return true;
}

struct hash_fn {
    size_t operator() (const vii& v) const {
        size_t ret = 0, p = 51, pp = 1;
        for (auto [x, y] : v) {
            ret += x * pp;
            pp *= p;
            ret += y * pp;
            pp *= p;
        }
        return ret;
    }
};  

ll get_distances2(const Maze& maze) {
    unordered_map<vii, int, hash_fn> D;
    auto [_, dist] = get_distances(maze);
    vii st;
    for (auto [x, y] : maze.robots) {
        st.emplace_back(x, y);
    }
    D[st] = 0;
    priority_queue<tuple<int, int, vii>> q;
    q.push({0, 0, move(st)});

    while (!q.empty()) {
        auto [_, d, v] = q.top();
        q.pop();
        if (d > D[v]) continue;
        if (is_done(maze, v))
            return d;

        for (auto [dx, dy] : vii{{1, 0}, {0, 1}, {-1, 0}, {0, -1}}) {
            vii nv{v};
            for (auto& [x, y] : nv) {
                if (maze.grid[x + dx][y + dy] != '#') {
                    x += dx;
                    y += dy;
                }
            }

            auto [it, ok] = D.try_emplace(nv, d + 1);
            if (!ok && it->second <= d + 1) continue;
            it->second = d + 1;

            int h = 0;
            for (auto [x, y] : nv) {
                h = max(h, dist[x][y]);
            }
            q.push({-(d + 1 + h), d + 1, move(nv)});
        }
    }
    assert(false);
    return -1;
}


void solve1() {
    ll ans = 1;
    for (const auto& m : in) {
        auto [dist, _] = get_distances(m);
        ans *= dist;
    }
    cout << ans << endl;
}

void solve2() {
    ll ans = 1;
    for (const auto& m : in) {
        ans *= get_distances2(m);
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