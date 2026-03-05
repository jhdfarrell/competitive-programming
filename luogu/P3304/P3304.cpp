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

constexpr int maxn = 200010;

struct Edge {
    int u, v, w, nxt;
} edges[maxn << 1];
int cnt_edge = 1, head[maxn];
void add(int u, int v, int w) {
    edges[++cnt_edge] = { u, v, w, head[u] };
    head[u] = cnt_edge;
}

int n, lst[maxn], vis[maxn << 1];
struct QNode {
    int pt;
    ll dis;
};
QNode findFurthest(const int source) {
    QNode rtn = { 0, -1LL };
    queue<QNode> que;
    que.push({ source, 0LL });
    lst[source] = 0;
    while (!que.empty()) {
        const QNode qn = que.front(); que.pop();
        const int u = qn.pt;
        if (qn.dis > rtn.dis) rtn = qn;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            const ll w = edges[vw].w;
            if (vw == (lst[u] ^ 1)) continue;
            que.push({ v, qn.dis + w });
            lst[v] = vw;
        }
    }
    return rtn;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n;
    for (int i = 1, u, v, w; i < n; ++i) {
        cin >> u >> v >> w;
        add(u, v, w);
        add(v, u, w);
    }
    const QNode Diam = findFurthest(findFurthest(1).pt);
    cout << Diam.dis << '\n';
    int fstLen = 0;
    for (int pt = Diam.pt; pt; pt = edges[lst[pt]].u, ++fstLen) {
        --edges[lst[pt]].w, --edges[lst[pt] ^ 1].w;
        ++vis[lst[pt]];
    }
    const QNode secDiam = findFurthest(findFurthest(1).pt);
    for (int pt = secDiam.pt; pt; pt = edges[lst[pt]].u) {
        ++vis[lst[pt]];
    }
    int ans = 0;
    for (int eg = 2; eg <= cnt_edge; eg += 2) {
        ans += (vis[eg] + vis[eg ^ 1] == 2);
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}