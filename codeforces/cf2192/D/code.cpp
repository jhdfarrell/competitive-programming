// #include <bits/stdc++.h>
#include <algorithm>
#include <cstring>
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
#define int ll
// #define mp make_pair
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
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

constexpr int maxn = 200010;

int n, a[maxn];
struct Edge {
    int u, v, nxt;
} edges[maxn * 2];
int cnt_edge = 1, head[maxn];
void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}
void clear(int n) {
    for (int i = 1; i <= n; ++i)
        head[i] = 0;
    cnt_edge = 1;
}

int fa[maxn];
int d[maxn], l[maxn], f[maxn];
ll s[maxn];
ll base[maxn];
void dfs(int u) {
    s[u] = a[u];
    f[u] = 0LL;
    base[u] = 0LL;
    d[u] = l[u];
    vector<int> V;
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa[u])
            continue;
        fa[v] = u;
        l[v] = l[u] + 1;
        dfs(v);
        d[u] = max(d[u], d[v]);
        base[u] += base[v] + s[v];
        s[u] += s[v];
        f[u] = max(f[u], f[v]);
        V.push_back(v);
    }

    int mx = 0;
    for (int v : V) {
        const ll cont = mx * (ll)s[v];
        f[u] = max(f[u], cont);
        mx = max(mx, d[v] - l[u]);
    }

    reverse(V.begin(), V.end());
    mx = 0;
    for (int v : V) {
        const ll cont = mx * (ll)s[v];
        f[u] = max(f[u], cont);
        mx = max(mx, d[v] - l[u]);
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        cin >> n;
        clear(n);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }

        dfs(1);

        for (int r = 1; r <= n; ++r) {
            const ll ans = base[r] + f[r];
            cout << ans << ' ';
        }
        cout << '\n';
    }

    return 0;
}