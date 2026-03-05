/*
i love nfls!!!!!!!
-by huidong jin 25824
*/
// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;

// #define ONLINE_JUDGE

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

void read(int& x) {
    x = 0;
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        x = x * 10 + c - '0',
        c = getchar();
}

#define mp make_pair

constexpr int mvs[][2] = { {0, 1} , {1, 0} , {0, -1}, {-1, 0}, {1, 1} , {-1, -1} , {1, -1}, {-1, 1} };

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n, m;
    cin >> n >> m;
    map<pair<int, int>, bool> grid;

    ll ans = 0LL;

    bool inverted = 0;

    auto out_grid = [&n](int row, int col) {
        return !(row >= 1 && row <= n && col >= 1 && col <= n);
    };

    auto calc_adj_grids = [&out_grid](int row, int col) {
        int rtn = 8;
        for (int mv_id = 0; mv_id < 8; ++mv_id) {
            const int dx = mvs[mv_id][0], dy = mvs[mv_id][1];
            if (out_grid(row + dx, col + dy))
                --rtn;
        }
        return rtn;
    };

    auto calc_adj_bombs = [&grid](int row, int col) {
        int rtn = 0;
        for (int mv_id = 0; mv_id < 8; ++mv_id) {
            const int dx = mvs[mv_id][0], dy = mvs[mv_id][1];
            if (grid[mp(row + dx, col + dy)])
                ++rtn;
        }
        return rtn;
    };

    auto add = [&n, &m, &grid, &inverted, &ans, &calc_adj_bombs, &calc_adj_grids](int row, int col) {
        if (!inverted && grid[mp(row, col)] || inverted && !grid[mp(row, col)]) {
            return;
        } else {
            const int adj_bombs = calc_adj_bombs(row, col);
            const int adj_grids = calc_adj_grids(row, col);
            const int cont = adj_grids - adj_bombs * 2;
            if (!inverted)
                ans += cont;
            else
                ans -= cont;
            grid[mp(row, col)] ^= 1;
        }
    };

    auto rem = [&n, &m, &grid, &inverted, &ans, &calc_adj_bombs, &calc_adj_grids](int row, int col) {
        if (!inverted && grid[mp(row, col)] || inverted && !grid[mp(row, col)]) {
            const int adj_bombs = calc_adj_bombs(row, col);
            const int adj_grids = calc_adj_grids(row, col);
            const int cont = adj_grids - adj_bombs * 2;
            if (!inverted)
                ans -= cont;
            else
                ans += cont;
            grid[mp(row, col)] ^= 1;
        } else {
            return;
        }
    };

    for (int i = 1; i <= m; ++i) {
        int tp, x, y;
        cin >> tp;
        if (tp == 1) {
            cin >> x >> y;
            add(x, y);
        } else if (tp == 2) {
            cin >> x >> y;
            rem(x, y);
        } else if (tp == 3) {
            cin >> x >> y;
            const int gxy = grid[mp(x, y)];
            if (!inverted && gxy || inverted && !gxy) {
                rem(x, y);
            } else {
                add(x, y);
            }
            inverted ^= 1;
            // for (int i = 1; i <= n; ++i)
            //     for (int j = 1; j <= n; ++j)
            //         grid[mp(i, j)] ^= 1;
        } else {
            cout << ans << '\n';
        }
    }

    return 0;
}

// 5 6
// 1 4 2
// 1 3 3
// 4
// 3 3 2
// 2 3 3
// 4
