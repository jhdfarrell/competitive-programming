#include <iostream>
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>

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

constexpr int maxn = 1010, maxm = 10010;

struct Map {
    struct Edge {
        int u, v, w, nxt;
    } edges[maxm];
    int cnt_edge = 1, head[maxn];
    void clear() {
        cnt_edge = 1;
        memset(head, 0, sizeof(head));
    }
    void add(int u, int v, int w) {
        edges[++cnt_edge] = { u, v, w, head[u] };
        head[u] = cnt_edge;
    }
} mp;

int n, m, s, e, dis[maxn], ans[maxn], ans_sec[maxn];

void dijkstra() {
    memset(dis, 0x3f, sizeof(dis));
    memset(ans, 0, sizeof(ans));
    memset(ans_sec, 0, sizeof(ans_sec));
    struct QueNode {
        bool type;
        int dis, node;
        constexpr bool operator<(const QueNode &oth) const {
            return dis > oth.dis;
        }
    };
    priority_queue<QueNode, vector<QueNode>> que;
    que.push({ 0, 0, s }), que.push({ 1, 1, s });
    dis[s] = 0, ans[s] = 1;
    while (!que.empty()) {
        const bool type = que.top().type;
        const int u = que.top().node, cur = que.top().dis;
        que.pop();
        if (!type && cur != dis[u] || type && cur != dis[u] + 1) continue;
        for (int vw = mp.head[u]; vw; vw = mp.edges[vw].nxt) {
            const int v = mp.edges[vw].v, w = mp.edges[vw].w;
            if (!type) {
                if (dis[v] > dis[u] + w) {
                    ans_sec[v] = 0;
                    if (dis[v] == dis[u] + w + 1)
                        ans_sec[v] += ans[v];
                    dis[v] = dis[u] + w;
                    ans[v] = ans[u];
                    que.push({ 0, dis[v], v });
                    que.push({ 1, dis[v] + 1, v });
                } else if (dis[v] < dis[u] + w) {
                    if (dis[u] + w - 1 == dis[v])
                        ans_sec[v] += ans[u];
                } else {
                    ans[v] += ans[u];
                }
            } else if (dis[v] == dis[u] + w) {
                ans_sec[v] += ans_sec[u];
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
    int T; cin >> T;
    while (T--) {
        cin >> n >> m;
        mp.clear();
        for (int i = 1, u, v, w; i <= m; ++i) {
            cin >> u >> v >> w;
            mp.add(u, v, w);
        }
        cin >> s >> e;
        dijkstra();
        cout << ans[e] + ans_sec[e] << '\n';
    }
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}