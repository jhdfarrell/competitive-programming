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

constexpr int maxn = 200010, maxm = 400010, mlg = 31;
// constexpr int maxn = 20, maxm = 40, mlg = 5;

int n, m;
int fa[maxn];
struct Edge {
    int u, v, w;
} edges[maxm];

int find(int u) {
    return fa[u] == u ? u : fa[u] = find(fa[u]);
}

void merge(int u, int v) {
    fa[find(u)] = find(v);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        edges[i] = Edge({ u,v,w });
    }

    int ans = 0;
    for (int k = mlg - 1; k >= 0; --k) {
        const int cur_and = (ans | 1 << k);
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
        for (int i = 1; i <= m; ++i) {
            const int u = edges[i].u, v = edges[i].v, w = edges[i].w;
            if ((w & cur_and) >= cur_and) {
                merge(u, v);
            }
        }
        if (find(1) == find(n))
            ans = cur_and;
    }

    cout << ans << '\n';

    return 0;
}