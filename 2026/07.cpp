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

pii to_nums(const string& s) {
    istringstream iss(s);
    int x, y;
    char c;
    iss >> x >> c >> y;
    return {x, y};
}

map<string, pii> coords;

void load() {
    using Row = vector<pair<int, ld>>;
    vector<Row> eqs;

    map<string, int> id;
    auto get_id = [&](const string& name) {
        if (!id.contains(name)) {
            int sz = id.size();
            id[name] = sz;
        }
        return id[name];
    };
    get_id("_x");
    get_id("_y");

    string s;
    while (getline(cin, s)) {
        istringstream iss(s);
        string a[6];
        for (int i = 0; i < 6; i++) {
            iss >> a[i];
        }

        if (a[2] == "at") {
            auto [x, y] = to_nums(a[3]);
            eqs.push_back({{get_id(a[0]), 1}, {get_id("_x"), x}, {get_id("_y"), y}});
        } else if (a[2] == "between") {
            eqs.push_back({{get_id(a[0]), 2}, {get_id(a[3]), -1}, {get_id(a[5]), -1}});
        } else {
            auto [x, y] = to_nums(a[2]);
            eqs.push_back({{get_id(a[0]), 1}, {get_id(a[4]), -1}, {get_id("_x"), x}, {get_id("_y"), y}});
        }
    }

    int n = eqs.size();
    int m = id.size();

    vector<vector<ld>> mat(n, vector<ld>(m, 0));
    for (int i = 0; i < n; i++) {
        for (auto& [idx, val] : eqs[i]) {
            mat[i][idx] += val;
        }
    }

    // Gaussian elimination
    vi pivot(m, -1);
    for (int row = 0, col = m - 1; col >= 2 && row < n; col--) {
        int mx = row;
        for (int i = row; i < n; i++) {
            if (fabsl(mat[i][col]) > fabsl(mat[mx][col]))
                mx = i;
        }
        if (fabsl(mat[mx][col]) < 1e-9) continue;

        pivot[col] = row;
        swap(mat[mx], mat[row]);
        ld div = mat[row][col];
        for (int j = 0; j <= col; j++) {
            mat[row][j] /= div;
        }

        for (int i = 0; i < n; i++) {
            if (i != row && fabsl(mat[i][col]) > 1e-9) {
                ld fact = mat[i][col];
                for (int j = 0; j <= col; j++) {
                    mat[i][j] -= fact * mat[row][j];
                }
            }
        }
        row++;
    }

    for (auto& [name, col] : id) {
        if (name[0] == '_') continue;
        int r = pivot[col];
        if (r != -1) {
            coords[name] = {llround(mat[r][0]), llround(mat[r][1])};
        }
    }
}


void solve1() {
    assert(coords.contains("SHOVEL"));
    cout << coords["SHOVEL"].first << "," << coords["SHOVEL"].second << endl;
}

void solve2() {
    assert(coords.contains("X"));
    cout << coords["X"].first << "," << coords["X"].second << endl;
}

 
int32_t main() {
    cin.sync_with_stdio(false);
    cin.tie(0);
    load();
    solve1();
    solve2();
    return EXIT_SUCCESS;
}