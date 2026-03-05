#include <iostream>
#include <cstdio>
#include <cstring>
#include <iomanip>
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

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 105;

int n, conn[maxn][maxn], dis[maxn][maxn];
ll path[maxn][maxn];

void dijkstra(int source, int dis[], ll path[]) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> que;
    que.push({ 0, source }); dis[source] = 0, path[source] = 1LL;
    while (!que.empty()) {
        const int u = que.top().second, cur = que.top().first; que.pop();
        if (dis[u] != cur) continue;
        for (int v = 1; v <= n; ++v) {
            const int w = conn[u][v];
            if (dis[u] + w < dis[v]) {
                dis[v] = dis[u] + w;
                path[v] = path[u];
                que.push({ dis[v], v });
            } else if (dis[u] + w == dis[v]) {
                path[v] += path[u];
            }
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    constexpr int inf = 0x3f3f3f3f;
    memset(conn, 0x3f, sizeof conn);
    memset(dis, 0x3f, sizeof dis);
    int m; cin >> n >> m;
    for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w;
        conn[u][v] = conn[v][u] = w;
        // path[u][v] = path[v][u] = 1;
    }
    for (int i = 1; i <= n; ++i)
        dijkstra(i, dis[i], path[i]);
    // memcpy(dis, conn, sizeof(dis));
    // for (int i = 1; i <= n; ++i) dis[i][i] = 0;
    // for (int k = 1; k <= n; ++k) {
    //     for (int i = 1; i <= n; ++i) {
    //         for (int j = 1; j <= n; ++j) {
    //             if (dis[i][j] > dis[i][k] + dis[k][j]) {
    //                 dis[i][j] = dis[i][k] + dis[k][j];
    //                 path[i][j] = path[i][k] * path[k][j];
    //             } else if (dis[i][j] == dis[i][k] + dis[k][j])
    //                 path[i][j] += dis[i][k] * dis[k][j];
    //         }
    //     }
    // }
    for (int k = 1; k <= n; ++k) {
        long double ans = 0.0;
        for (int i = 1; i <= n; ++i) {
            if (i == k) continue;
            for (int j = 1; j <= n; ++j) {
                if (j == k) continue;
                if (dis[i][k] + dis[k][j] == dis[i][j])
                    ans += (path[i][k] * path[k][j]) / (long double)path[i][j];
            }
        }
        cout << fixed << setprecision(3) << ans << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}