#include <iostream>
#include <queue>
#include <cstring>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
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

constexpr int maxn = 10010;
constexpr int maxm = 100010;

struct Edge {
    int u = 0, v = 0, w = 0;
    Edge *next = nullptr;
};

struct Map {
    int n_edges = 0;
    Edge edges[maxm], *head[maxn];
    inline void add(const int u, const int v, const int w) {
        head[u] = &(edges[++n_edges] = { u,v,w,head[u] });
    }
}mp;

int n_cows[maxn];

inline void input(int &n, int &m, int &t) {
    cin >> n >> m >> t;
    
    for (int i = 1; i <= n; ++i)
        cin >> n_cows[i];
    
    int u, v, w;
    for (int i = 1; i <= m; ++i) {
        cin >> u >> v >> w;
        mp.add(u, v, w), mp.add(v, u, w);
    }
}

struct QNode {
    int id, from;
    ll time_cost;
    constexpr bool operator<(const QNode &oth) const {
        return time_cost != oth.time_cost ? time_cost > oth.time_cost : from > oth.from;
    }
};

int nxt[maxn], passed[maxn];
ll time_cost[maxn];

bool vis[maxn];
inline void dijkstra() {
    priority_queue<QNode> que;
    que.push({ 1,0,0 });
    while (!que.empty()) {
        const QNode top = que.top(); que.pop();
        if (vis[top.id])
            continue;
        vis[top.id] = true;

        nxt[top.id] = top.from;
        time_cost[top.id] = top.time_cost;

        for (Edge *edge = mp.head[top.id]; edge != nullptr; edge = edge->next) {
            if(debug) cout << '\n' << "edge: " << edge->u << ' ' << edge->v;
            if (!vis[edge->v])
                que.push({ edge->v,top.id,top.time_cost + edge->w });
        }
    }
}

int out[maxn];
inline void passToBarn(int x) {
    while (x) {
        passed[nxt[x]] += passed[x];
        if (--out[nxt[x]] == 0) {
            out[nxt[x]] = 1;
            x = nxt[x];
        } else break;
    }
}
inline void integrate(const int n) {
    for (int i = 1; i <= n; ++i)
        passed[i] = n_cows[i];
    for (int i = 1; i <= n; ++i)
        ++out[nxt[i]];
    for (int i = 1; i <= n; ++i)
        if (!out[i])
            passToBarn(i);
}

inline ll solve(const int n, const int t) {
    ll ans = 0;
    for (int i = 2; i <= n; ++i) {
        ans = max(ans, (time_cost[i] - t) * passed[i]);
    }
    return ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "shortcut.in";
    constexpr char *WRITE_FILE_NAME = "shortcut.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m, t;

    input(n, m, t);
    dijkstra();
    integrate(n);
    if(debug) for (int i = 1; i <= n; ++i) {
        cout << '\n' << i << ' ' << nxt[i] << ' ' << passed[i] << ' ' << time_cost[i];
    }
    if(debug) cout << '\n';
    cout << solve(n, t);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}