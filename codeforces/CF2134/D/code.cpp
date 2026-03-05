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
    int u, v, nxt;
} edges[maxn << 1];
int cnt_edge = 1, head[maxn];

void clear(int n) {
    memset(head, 0, sizeof(int) * (n + 1));
    cnt_edge = 1;
}

void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int dfs1(int u, int fa) {
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa)
            continue;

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
        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }

        dfs1(1);
    }

    return 0;
}