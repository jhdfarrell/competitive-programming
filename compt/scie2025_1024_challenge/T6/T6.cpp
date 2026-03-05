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

constexpr int maxn = 1000010;

struct Grid {
    int mp[3][3];
    Grid() {
        int cnt = 0;
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                mp[row][col] = ++cnt;
    }
    int key() const {
        int rtn = 0;
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                rtn = rtn * 10 + mp[row][col];
        return rtn;
    }
    void operator=(const Grid& oth) {
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col)
                mp[row][col] = oth.mp[row][col];
    }
};

Grid make_grid(int grid_id) {
    Grid rtn;
    for (int row = 2; row >= 0; --row)
        for (int col = 2; col >= 0; --col)
            rtn.mp[row][col] = grid_id % 10,
            grid_id /= 10;
    return rtn;
}

Grid rotate(const Grid& grid, int row, int col) {
    Grid rtn;
    rtn = grid;
    assert(row < 2 && col < 2);
    rtn.mp[row][col] = grid.mp[row + 1][col];
    rtn.mp[row][col + 1] = grid.mp[row][col];
    rtn.mp[row + 1][col] = grid.mp[row + 1][col + 1];
    rtn.mp[row + 1][col + 1] = grid.mp[row][col + 1];
    return rtn;
}

Grid rotate_anti(const Grid& grid, int row, int col) {
    Grid rtn;
    rtn = grid;
    assert(row < 2 && col < 2);
    rtn.mp[row][col] = grid.mp[row][col + 1];
    rtn.mp[row][col + 1] = grid.mp[row + 1][col + 1];
    rtn.mp[row + 1][col] = grid.mp[row][col];
    rtn.mp[row + 1][col + 1] = grid.mp[row + 1][col];
    return rtn;
}

unordered_map<int, pair<int, char>> mp;
unordered_map<int, int> dist;
int cnt = 0;
constexpr int max_number = 362880;

struct QueNode {
    int grid_id;
    int dist;
    int fa;
    char last_char;
    constexpr bool operator<(const QueNode& oth) const {
        return dist > oth.dist;
    }
};

constexpr char oper_name[2][2] = { {'A', 'B' }, { 'C', 'D' } };

void dijkstra(Grid original) {
    dist[original.key()] = 0;
    priority_queue<QueNode> que;
    que.push(QueNode({ original.key(), 0, 0, 'X' }));
    while (!que.empty()) {
        const QueNode top = que.top();
        const Grid u = make_grid(top.grid_id);
        const int u_key = top.grid_id;
        const auto cur_dist = top.dist;
        const int u_fa = top.fa;
        const char last_char = top.last_char;
        que.pop();

        mp[u_key] = make_pair(u_fa, last_char);

        if (cur_dist != dist[u_key] || cur_dist >= 1010)
            continue;
        else
            ++cnt;
        if (cnt >= max_number)
            return;

        for (int row = 0; row < 2; ++row) {
            for (int col = 0; col < 2; ++col) {
                const Grid next_grid = rotate(u, row, col);
                const int next_id = next_grid.key();
                if (dist.find(next_id) == dist.end() || cur_dist + 1 < dist[next_id]) {
                    dist[next_id] = cur_dist + 1;
                    que.push(QueNode({ next_id, cur_dist + 1, u_key, oper_name[row][col] }));
                }
            }
        }
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    Grid original;
    dijkstra(original);

    Grid input_grid;
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 3; ++col)
            cin >> input_grid.mp[row][col];

    if (dist.find(input_grid.key()) != dist.end()) {
        cout << "YES\n";
        if (input_grid.key() == 123456789) {
            cout << "AAAA" << '\n';
        } else {
            stack<char> output;
            int cur_id = input_grid.key();
            while (cur_id != 123456789) {
                output.push(mp[cur_id].second);
                cur_id = mp[cur_id].first;
            }
            while (!output.empty()) {
                cout << output.top();
                output.pop();
            }
            cout << '\n';
        }
    } else {
        cout << "NO\n";
    }

    return 0;
}