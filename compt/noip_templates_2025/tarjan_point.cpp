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

constexpr int maxn = 20010, maxm = 100010 * 2;

struct Map {
    struct Edge {
        int u, v, nxt;
    } edges[maxm];
    int cnt_edge = 1, head[maxn];
    inline void add(int u, int v) {
        edges[++cnt_edge] = { u, v, head[u] };
        head[u] = cnt_edge;
    }
} mp1;

int n, m;

vector<int> ans;

int cnt_dfn = 0;
int dfn[maxn], low[maxn];
void tarjan(const int u, const int no = 0) {
    low[u] = dfn[u] = ++cnt_dfn;
    bool is = false;
    int cnt = 0;
    for (int vw = mp1.head[u]; vw; vw = mp1.edges[vw].nxt) {
        const int v = mp1.edges[vw].v;
        if (!dfn[v]) {
            ++cnt;
            tarjan(v, vw ^ 1);
            low[u] = min(low[u], low[v]);
            is |= (low[v] >= dfn[u]);
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (no != 0 && is)
        ans.push_back(u);
    else if (!no) {
        if (cnt > 1)
            ans.push_back(u);
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, m) {
        int u, v;
        cin >> u >> v;
        mp1.add(u, v);
        mp1.add(v, u);
    }

    rep(i, 1, n)
        if (!dfn[i])
            tarjan(i);

    cout << ans.size() << '\n';
    sort(ans.begin(), ans.end());
    for (int x : ans)
        cout << x << ' ';
    cout << '\n';

    return 0;
}