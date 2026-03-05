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
} pos, rev;

int n, m, s, e, k, ass[maxn], vis[maxn];

void dijkstra() {
    memset(ass, 0x3f, sizeof ass);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> que;
    que.push({ 0, e }), ass[e] = 0;
    while (!que.empty()) {
        const int u = que.top().second, cur = que.top().first;
        que.pop();
        if (ass[u] != cur) continue;
        for (int vw = rev.head[u]; vw; vw = rev.edges[vw].nxt) {
            const int v = rev.edges[vw].v, w = rev.edges[vw].w;
            if (ass[u] + w < ass[v]) {
                ass[v] = ass[u] + w;
                que.push({ ass[v], v });
            }
        }
    }
}

int aStar() {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> que;
    que.push({ ass[s], s });
    while (!que.empty()) {
        const int u = que.top().second, guess = que.top().first;
        que.pop();
        if (vis[u] == k) continue;
        if (++vis[u] == k && u == e) return guess;
        for (int vw = pos.head[u]; vw; vw = pos.edges[vw].nxt) {
            const int v = pos.edges[vw].v, w = pos.edges[vw].w;
            que.push({ guess - ass[u] + w + ass[v], v });
        }
    }
    return -1;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> m;
    for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w;
        pos.add(u, v, w), rev.add(v, u, w);
    }
    cin >> s >> e >> k;
    dijkstra();
    if (s == e) ++k;
    cout << aStar();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}