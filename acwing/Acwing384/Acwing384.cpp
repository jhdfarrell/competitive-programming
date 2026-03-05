#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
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

constexpr int maxn = 20010, maxm = 60010, maxp = 21;

struct Map {
    struct Edge {
        int u, v, w, nxt;
    } edges[maxm];
    int cnt_edge = 1, head[maxn];
    void add(int u, int v, int w) {
        if (u < 0 || v < 0)
            while (1);
        edges[++cnt_edge] = { u, v, w, head[u] };
        head[u] = cnt_edge;
    }
} mp;

int n, p, ind, c[maxp], dis[maxn];

void input() {
    cin >> n >> p;
    for (int i = 1; i <= p; ++i)
        cin >> c[i];
}

void construct() {
    for (int floor = 1; floor <= n; ++floor) {
        for (int panel = 1; panel <= p; ++panel) {
            ++ind;
            if (panel > 1) mp.add(ind, ind - 1, 1);
            if (panel < p) mp.add(ind, ind + 1, 1);
            const int nfloor = floor + c[panel];
            if (nfloor != floor && nfloor <= n && nfloor >= 1)
                mp.add(ind, ind + (nfloor - floor) * p, (nfloor > floor ? nfloor - floor << 1 : floor - nfloor << 1));
        }
    }
}

void dijkstra(const int source) {
    memset(dis, 0x3f, sizeof dis);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> que;
    que.push({ 0, source }), dis[source] = 0;
    while (!que.empty()) {
        const int u = que.top().second, cur = que.top().first;
        que.pop();
        if (cur != dis[u]) continue;
        for (int vw = mp.head[u]; vw; vw = mp.edges[vw].nxt) {
            const int v = mp.edges[vw].v, w = mp.edges[vw].w;
            if (dis[u] + w < dis[v]) {
                dis[v] = dis[u] + w;
                que.push({ dis[v], v });
            }
        }
    }
}

void calc() {
    for (int panel = 1; panel <= p; ++panel)
        if (!c[panel]) {
            dijkstra(panel);
        }
    int ans = 0x3f3f3f3f;
    for (int panel = 1; panel <= p; ++panel)
        ans = min(ans, dis[(n - 1) * p + panel]);
    cout << (ans == 0x3f3f3f3f ? -1 : ans);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); construct(); calc();
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}