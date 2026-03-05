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
#include <cstring>
#include <cassert>
using namespace std;
typedef long long ll;

inline void massert(const bool exp) {
    if (!exp) {
        #ifndef ONLINE_JUDGE
        while (1);
        #endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

inline int binarySearchRt(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int binarySearchLt(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

constexpr int maxn = 1005;

int n, m, A[maxn][maxn], B[maxn][maxn];
bool orig[maxn][maxn], targ[maxn][maxn];

bool vis_row[maxn], vis_col[maxn];

void dfs(const bool is_col, const int id) {
    if (is_col && vis_col[id] || !is_col && vis_row[id])
        return;
    if (is_col) {
        vis_col[id] = true;
        for (int i = 1; i <= n; ++i)
            if (!targ[i][id])
                dfs(0, i);
    } else {
        vis_row[id] = true;
        for (int i = 1; i <= m; ++i)
            if (targ[id][i])
                dfs(1, i);
    }
}

int cnt_idx = 0;
vector<int> V[maxn << 1];
int alloc_row[maxn], alloc_col[maxn];

bool vis[maxn << 1], in_stk[maxn << 1];
bool findCirc(const int u) {
    if (vis[u]) return false;
    in_stk[u] = true;
    vis[u] = true;
    bool rtn = false;
    for (int v : V[u]) {
        if (in_stk[v]) {
            rtn = true;
            break;
        }
        rtn |= findCirc(v);
        if (rtn) break;
    }
    in_stk[u] = false;
    return rtn;
}

bool solve() {
    memset(vis_row, 0, sizeof vis_row);
    memset(vis_col, 0, sizeof vis_col);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (targ[i][j] && !orig[i][j])
                dfs(1, j);
            else if (orig[i][j] && !targ[i][j])
                dfs(0, i);
    while (cnt_idx) V[cnt_idx--].clear();
    for (int i = 1; i <= n; ++i)
        if (vis_row[i]) alloc_row[i] = ++cnt_idx;
    for (int i = 1; i <= m; ++i)
        if (vis_col[i]) alloc_col[i] = ++cnt_idx;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (vis_row[i] && vis_col[j]) {
                if (targ[i][j]) V[alloc_row[i]].push_back(alloc_col[j]);
                else V[alloc_col[j]].push_back(alloc_row[i]);
            }
        }
    }
    memset(vis, 0, sizeof vis);
    bool rtn = true;
    for (int i = 1; i <= cnt_idx; ++i) {
        rtn &= !findCirc(i);
        if (!rtn) break;
    }
    return rtn;
}

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif
    
    int T; cin >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                cin >> A[i][j];
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                cin >> B[i][j];
        bool valid = true;
        for (int k = 0; k < 32; ++k) {
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= m; ++j)
                    orig[i][j] = A[i][j] & 1, A[i][j] >>= 1;
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= m; ++j)
                    targ[i][j] = B[i][j] & 1, B[i][j] >>= 1;
            if (!solve()) {
                valid = false;
                break;
            }
        }
        if (valid) cout << "yes\n";
        else cout << "no\n";
    }

    return 0;
}