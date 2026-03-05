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
#include <cstring>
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

constexpr int maxn = 5010, maxm = 5010 * 2;

ll dis[maxn];

int n, m;
struct Edge {
    int u, v, w, nxt;
} edges[maxm];
int cnt_edge = 0, head[maxn];
inline void add(int u, int v, int w) {
    edges[++cnt_edge] = { u, v, w, head[u] };
    head[u] = cnt_edge;
}

bool spfa() {
    struct QueNode {
        int u, ln;
        ll dist;
        inline QueNode(int u, int ln, ll dist) : u(u), ln(ln), dist(dist) {}
    };
    queue<QueNode> que;
    memset(dis, 0x3f, sizeof(dis));
    dis[0] = 0;
    que.emplace(0, 1, 0);
    while (!que.empty()) {
        const int u = que.front().u, ln = que.front().ln;
        const ll dist = que.front().dist;
        que.pop();
        if (dist != dis[u])
            continue;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v, w = edges[vw].w;
            if (dist + w < dis[v]) {
                dis[v] = dist + w;
                if (ln == n + 1)
                    return true;
                que.emplace(v, ln + 1, dis[v]);
            }
        }
    }
    return false;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, m) {
        int c, c1, y;
        cin >> c >> c1 >> y;
        add(c1, c, y);
    }
    rep(i, 1, n)
        add(0, i, 0);
    if (spfa()) {
        cout << "NO\n";
    } else {
        rep(i, 1, n)
            cout << dis[i] << ' ';
        cout << '\n';
    }

    return 0;
}