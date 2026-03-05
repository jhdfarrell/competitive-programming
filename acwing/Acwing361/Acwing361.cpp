#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>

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

constexpr int maxn = 1010, maxm = 5010, maxans = 1000000, eps = 1000;

int n, m, val[maxn];

struct Node {
    int v, w, nxt;
} nodes[maxm];
int cnt, head[maxn];
void add(int u, int v, int w) {
    nodes[++cnt] = { v, w, head[u] };
    head[u] = cnt;
}

bool vis[maxn];
ll dis[maxn];
int step[maxn];
pair<int, ll> que[maxans + 10];
bool spfa(int very_start, int K) {
    int lp = 1, rp = 0;
    que[++rp] = { very_start, 0LL };
    dis[very_start] = 0;
    while (lp <= rp) {
        const int u = que[lp].first;
        const ll cur = que[lp].second;
        ++lp;
        if (cur != dis[u]) continue;
        vis[u] = true;
        for (int vw = head[u]; vw; vw = nodes[vw].nxt) {
            const int v = nodes[vw].v;
            const ll w = (ll)K * nodes[vw].w - val[v] * eps;
            if (dis[u] + w <= dis[v]) {
                dis[v] = dis[u] + w;
                step[v] = step[u] + 1;
                que[++rp] = { v, dis[v] };
                if (step[v] >= n)
                    return true;
                continue;
            }
        }
    }
    return false;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> val[i];
    for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w;
        add(u, v, w);
    }
    int lt = 1, rt = maxans * eps, mid;
    while (lt <= rt) {
        memset(vis, 0, sizeof(vis));
        memset(dis, 0x3f, sizeof(dis));
        memset(step, 0, sizeof(step));
        mid = lt + rt >> 1;
        for (int i = 1; i <= n; ++i) {
            if (vis[i]) continue;
            if (spfa(i, mid)) {
                lt = mid + 1;
                break;
            }
        }
        if (lt <= mid) rt = mid - 1;
    }
    --lt;
    cout << lt / eps << '.';
    lt = (lt + 5) / 10 % 100;
    cout << (lt >= 10 ? string() : string("0")) << lt;
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}