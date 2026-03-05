#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <functional>
#include <set>
#include <queue>
#include <iomanip>
using namespace std;
typedef pair<int, int> pii;
#define mp make_pair
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define fi first
#define se second
typedef long long ll;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif
    
    int n,m;
    cin >> n >> m;
    
    struct Edge {
        int u, v, nxt;
    } *edges = new Edge[m * 2 + 2];
    int *head = new int[n + 1], cnt_edge = 1;
    memset(head, 0, sizeof(int) * (n + 1));
    auto add = [&edges, &head, &cnt_edge](const int u, const int v) {
        edges[++cnt_edge] = { u, v, head[u] };
        head[u] = cnt_edge;
    };

    vector<int> ex(n + 1, 1), deg(n + 1, 0);
    for (int i = 1, u, v; i <= m; ++i)
        cin >> u >> v, add(u, v), add(v, u), ++deg[u], ++deg[v];

    priority_queue<pii, vector<pii>, greater<pii>> heap;
    rep(i, 1, n) heap.push(mp(deg[i], i));

    vector<pii> dels;
    while (!heap.empty()) {
        while (!heap.empty() && deg[heap.top().se] != heap.top().fi)
            heap.pop();
        if (heap.empty())
            break;
        const int u = heap.top().se; heap.pop();
        dels.push_back(mp(u, deg[u]));
        ex[u] = 0;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            if (!ex[v]) continue;
            heap.push(mp(--deg[v], v));
        }
    }

    ll ans = 0LL;
    
    int *fa = new int[n + 1], *sz = new int[n + 1];
    rep(i, 1, n) fa[i] = i, sz[i] = 1;
    function<int(int)> find = [&fa, &find](const int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    };
    auto merge = [&fa, &find, &sz](int u, int v) {
        u = find(u), v = find(v);
        if (u != v)
            fa[u] = v, sz[v] += sz[u];
    };

    reverse(dels.begin(), dels.end());
    for (pii &del : dels) {
        const int u = del.fi, deg = del.se;
        ex[u] = 1;
        for (int vw = head[u]; vw; vw = edges[vw].nxt) {
            const int v = edges[vw].v;
            if (ex[v]) merge(u, v);
        }
        ans = max(ans, deg * (ll)sz[find(u)]);
    }

    cout << ans << '\n';

    return 0;
}