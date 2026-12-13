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

struct Room {
    string mun, rec;
};

unordered_map<char, Room> rooms;
int n = -1;

void load() {
    string s;
    while (cin >> s) {
        cin >> s;
        Room room;
        char name = s[1];
        cin >> s;
        room.rec += s;
        n = s.size();
        for (int i = 1; i < n; i++) {
            cin >> s;
            room.rec += s;
        }
        for (int i = 0; i < n; i++) {
            cin >> s;
            room.mun += s;
        }
        rooms[name] = room;
    }
}

using Mat = array<array<ll, 4>, 4>;
unordered_map<char, Mat> dist, ndist;

void init() {
    for (auto& arr : dist['.']) {
        arr.fill(1);
    }
    for (auto& arr : dist['#']) {
        arr.fill(-1);
    }
}

constexpr int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
vector<ll> D;

Mat compute_dist(const string& s) {
    Mat res;
    for (auto& arr : res) {
        arr.fill(-1);
    }

    auto get_v = [](int x, int y, int dir) {
        return (x * n + y) * 4 + dir;
    };

    for (int dir = 0; dir < 4; dir++) {
        D.assign(n * n * 4, -1);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> q;
        for (int i = 0; i < n; i++) {
            int x = (dir == 0 ? 0 : (dir == 1 ? n - 1 : i));
            int y = (dir == 2 ? 0 : (dir == 3 ? n - 1 : i));
            int v = get_v(x, y, dir);
            D[v] = 0;
            q.emplace(0, v);
        }
        while (!q.empty()) {
            auto [d, v] = q.top();
            q.pop();
            if (d > D[v]) continue;
            int x = v / 4 / n;
            int y = v / 4 % n;
            int in_dir = v % 4;

            assert(dist.contains(s[v / 4]));
            const Mat& dists = dist[s[v / 4]];
            for (int out_dir = 0; out_dir < 4; out_dir++) {
                if (dists[in_dir][out_dir] == -1) continue;
                ll nd = d + dists[in_dir][out_dir];
                int nx = x + dx[out_dir];
                int ny = y + dy[out_dir];
                if (nx < 0 || nx >= n || ny < 0 || ny >= n) {
                    if (res[dir][out_dir] == -1 || nd < res[dir][out_dir])
                        res[dir][out_dir] = nd;
                    continue;
                }
                int u = get_v(nx, ny, out_dir ^ 1);
                if (D[u] == -1 || nd < D[u]) {
                    D[u] = nd;
                    q.emplace(nd, u);
                }
            }
        }
    }
    return res;
}

void solve1() {
    constexpr int ITERS = 9;
    for (const auto& [name, room] : rooms) {
        ndist[name] = compute_dist(room.mun);
    }
    swap(ndist, dist);
    ndist.clear();
    for (int i = 0; i < ITERS; i++) {
        for (const auto& [name, room] : rooms) {
            ndist[name] = compute_dist(room.rec);
        }
        swap(ndist, dist);
        ndist.clear();
    }
    cout << dist['T'][2][3] - 1 << endl;
}

void solve2() {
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