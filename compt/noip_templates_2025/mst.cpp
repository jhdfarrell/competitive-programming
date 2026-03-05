// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int mod = 1000000007;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 5010, maxm = 200010 * 2;

struct Edge {
    int u, v, w, nxt;
} edges[maxm];
int cnt_edge = 1, head[maxn];
inline void add(int u, int v, int w) {
    edges[++cnt_edge] = { u, v, w, head[u] };
    head[u] = cnt_edge;
}

int fa[maxn];
int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n, m;
    cin >> n >> m;
    rep(i, 1, m) {
        int u, v, w;
        cin >> u >> v >> w;
        add(u, v, w);
    }

    vector<int> inds;
    rep(i, 2, cnt_edge)
        inds.push_back(i);
    sort(inds.begin(), inds.end(), [](auto& a, auto& b) { return edges[a].w < edges[b].w; });

    rep(i, 1, n) fa[i] = i;

    ll ans = 0LL;
    int cnt = 0;
    for (int id : inds) {
        const int u = edges[id].u, v = edges[id].v, w = edges[id].w;
        const int fu = find(u), fv = find(v);
        if (fu == fv) continue;
        fa[fu] = fv;
        ans += w;
        ++cnt;
    }
    if (cnt == n - 1)
        cout << ans << '\n';
    else
        cout << "orz\n";

    return 0;
}