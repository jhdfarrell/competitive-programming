#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <queue>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;
typedef std::pair<int, int> pii;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 16, maxs = 1 << maxn, inf = 0x3f3f3f3f;
int lg2[maxs];

int n, val[maxn], dis[maxn][maxn], dp[maxs];

bool vis[maxn];
int pts[maxn], mn[maxn];
int prim(const int state) {
    memset(vis, 0, sizeof vis);
    memset(mn, 0x3f, sizeof(mn));
    int npt = 0;
    for (int s = state; s; s -= s & -s)
        pts[npt++] = lg2[s & -s];
    int sum = 0;
    priority_queue<pii, vector<pii>, greater<pii>> que;
    que.push({ 0, 0 });
    mn[pts[0]] = 0;
    int sz_mst = 0;
    while (!que.empty()) {
        const int u = que.top().second;
        que.pop();
        if (vis[pts[u]]) continue;
        vis[pts[u]] = true, ++sz_mst;
        sum += mn[pts[u]];
        for (int v = 0; v < npt; ++v) {
            if (!vis[pts[v]] && dis[pts[u]][pts[v]] < mn[pts[v]]) {
                mn[pts[v]] = dis[pts[u]][pts[v]];
                que.push({ mn[pts[v]], v });
            }
        }
    }
    return sz_mst == npt ? sum : inf;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    lg2[0] = -1;
    for (int i = 1; i < maxs; i <<= 1)
        lg2[i] = lg2[i >> 1] + 1;
    int m;
    memset(dis, 0x3f, sizeof dis);
    cin >> n >> m;
    for (int i = 0; i < n; ++i) cin >> val[i];
    for (int i = 0, u, v, w; i < m; ++i)
        cin >> u >> v >> w, dis[u][v] = dis[v][u] = w;
    const int S = 1 << n;
    for (int i = 0; i < S; ++i) {
        int sum = 0;
        for (int j = i; j; j -= (j & -j)) {
            const int lb = j & -j;
            sum += val[lg2[lb]];
        }
        if (!sum && i) dp[i] = prim(i);
        else dp[i] = inf;
    }
    for (int i = 0; i < S; ++i) {
        for (int j = i; j; j = j - 1 & i) {
            dp[i] = min(dp[i], dp[j] + dp[i ^ j]);
        }
    }
    if (dp[S - 1] == inf) cout << "Impossible";
    else cout << dp[S - 1];

    #ifndef TEST
    while (true);
    #endif

    return 0;
}