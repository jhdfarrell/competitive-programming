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
// #define int ll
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
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 1010 * 2;

int mp[maxn][maxn];

constexpr int max_nodes = (maxn * maxn + 26) * 2;
constexpr int max_edges = (maxn * maxn * 4 + maxn * maxn * 2);

int n, m;

struct Edge {
    int u, v, w, nxt;
} edges[max_edges];
int cnt_edges = 1, head[max_nodes];
inline void add(int u, int v, int w) {
    edges[++cnt_edges] = { u, v, w, head[u] };
    head[u] = cnt_edges;
}

constexpr int n_mvs = 4;
constexpr int mvs[][2] = { { 0, 1 }, { 0, -1 }, { 1, 0 }, { -1, 0 } };

constexpr int inf = 0x3f3f3f3f;
int dis[max_nodes];

void dijkstra() {
    struct QNode {
        int u, dist;
        constexpr bool operator<(const QNode& oth) const {
            return dist > oth.dist;
        }
        QNode(int u, int dist) : u(u), dist(dist) {
            //
        }
    };

    priority_queue<QNode> heap;
    memset(dis, 0x3f, sizeof(dis));
    dis[1] = 0;
    heap.emplace(QNode(1, 0));

    while (!heap.empty()) {
        const int u = heap.top().u, dist = heap.top().dist;
        heap.pop();
        assert(dist >= dis[u]);
        if (dist != dis[u])
            continue;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v, w = edges[vw].w;
            if (dis[u] + w < dis[v]) {
                dis[v] = dis[u] + w;
                heap.emplace(QNode(v, dis[v]));
            }
        }
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, n) {
        string s;
        cin >> s;
        rep(j, 1, m) {
            if (s[j - 1] == '#')
                mp[i][j] = -1;
            else if (s[j - 1] == '.')
                mp[i][j] = 0;
            else
                mp[i][j] = s[j - 1] - 'a' + 1;
        }
    }

    rep(i, 1, n)
        mp[i][0] = mp[i][m + 1] = -1;
    rep(j, 1, m)
        mp[0][j] = mp[n + 1][j] = -1;

    rep(i, 1, n) {
        rep(j, 1, m) {
            if (mp[i][j] == -1)
                continue;
            if (mp[i][j] != 0) {
                add(m * (i - 1) + j, m * n + mp[i][j], 1);
                add(m * n + mp[i][j], m * (i - 1) + j, 0);
            }
            for (int id = 0; id < n_mvs; ++id) {
                const int ni = i + mvs[id][0], nj = j + mvs[id][1];
                if (mp[ni][nj] == -1)
                    continue;
                assert(ni > 0 && nj > 0 && ni <= n && nj <= m);
                add(m * (i - 1) + j, m * (ni - 1) + nj, 1);
            }
        }
    }

    dijkstra();

    if (dis[n * m] != inf)
        cout << dis[n * m] << '\n';
    else
        cout << "-1\n";

    return 0;
}