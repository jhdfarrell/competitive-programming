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

constexpr int maxn = 200010;

struct Edge {
    int v, x, y;
};
vector<Edge> V[maxn];
vector<int> by_dep[maxn];
int fa[maxn], dep[maxn];
bool to_low[maxn];

int construct(int u, int fr = 0) {
    fa[u] = fr;
    dep[u] = dep[fa[u]] + 1;
    by_dep[dep[u]].push_back(u);

    for (Edge edge : V[u]) {
        const int v = edge.v, x = edge.x, y = edge.y;
        if (v == fa[u])
            to_low[u] = (x <= y);
        else
            construct(v, u);
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        for (int i = 1; i <= n; ++i)
            fa[i] = 0, dep[i] = 0, V[i].clear(), by_dep[i].clear();
        for (int i = 1; i < n; ++i) {
            int u, v, x, y;
            cin >> u >> v >> x >> y;
            V[u].push_back(Edge({ v, x, y }));
            V[v].push_back(Edge({ u, y, x }));
        }

        construct(1);

        vector<int> perm(n + 1, 0);
        int lower = 1, upper = n;
        for (int i = n; i > 1; --i) {
            if (by_dep[i].empty())
                continue;
            for (int u : by_dep[i])
                if (to_low[u])
                    perm[u] = lower++;
                else
                    perm[u] = upper--;
        }
        assert(lower == upper);
        perm[1] = lower;

        for (int i = 1; i <= n; ++i)
            cout << perm[i] << ' ';
        cout << '\n';
    }

    return 0;
}