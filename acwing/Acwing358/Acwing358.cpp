#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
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
// #define int ll

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 1000010, mlg = 21, infint = 0x3f3f3f3f;
constexpr ll infll = 0x3f3f3f3f3f3f3f3f;

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48,
        c = getchar();
}

int n, dep[maxn], st[mlg][maxn], diff[maxn];
bool on_circ[maxn], vis[maxn];
vector<pair<int, int>> circ[maxn];

struct Map {
    struct Node {
        int v, w, nxt;
    } nodes[maxn << 1];
    int cnt = 1, head[maxn] = { };
    void add(int u, int v, int w) {
        nodes[++cnt] = { v, w, head[u] }, head[u] = cnt;
    }
} mp;

void construct(int u, int fa) {
    vis[u] = true;
    dep[u] = dep[fa] + 1;
    st[0][u] = fa;
    for (int vw = mp.head[u]; vw; vw = mp.nodes[vw].nxt) {
        const int v = mp.nodes[vw].v, w = mp.nodes[vw].w;
        if (vis[v]) continue;
        construct(v, u);
    }
}

void initSt() {
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            st[k][i] = st[k - 1][st[k - 1][i]];
}

int getLca(int x, int y) {
    if (dep[x] < dep[y])
        swap(x, y);
    for (int k = mlg - 1; ~k; --k)
        if (dep[st[k][x]] >= dep[y])
            x = st[k][x];
    if (x == y) return x;
    for (int k = mlg - 1; ~k; --k)
        if (st[k][x] != st[k][y])
            x = st[k][x], y = st[k][y];
    return st[0][x];
}

void markDiff(int u, int fa) {
    vis[u] = true;
    for (int vw = mp.head[u]; vw; vw = mp.nodes[vw].nxt) {
        if ((vw ^ 1) == fa) continue;
        const int v = mp.nodes[vw].v, w = mp.nodes[vw].w;
        if (vis[v]) {
            const int lca = getLca(u, v);
            ++diff[u], ++diff[v], --diff[lca], --diff[st[0][lca]];
        } else markDiff(v, vw);
    }
}

void findCirc(int u, int fa) {
    vis[u] = true;
    for (int vw = mp.head[u]; vw; vw = mp.nodes[vw].nxt) {
        const int v = mp.nodes[vw].v, w = mp.nodes[vw].w;
        if (vis[v]) continue;
        findCirc(v, u), diff[u] += diff[v];
    }
    if (diff[u]) on_circ[u] = true;
}

ll dfsOnTree(int u, int fa) {
    ll rtn = 0LL;
    for (int vw = mp.head[u]; vw; vw = mp.nodes[vw].nxt) {
        if ((vw ^ 1) == fa) continue;
        const int v = mp.nodes[vw].v, w = mp.nodes[vw].w;
        if (on_circ[u] && on_circ[v]) continue;
        rtn = max(dfsOnTree(v, vw) + w, rtn);
    }
    return rtn;
}

int findNxtOnCirc(int u, int but) {
    for (int vw = mp.head[u]; vw; vw = mp.nodes[vw].nxt) {
        const int v = mp.nodes[vw].v, w = mp.nodes[vw].w;
        if ((vw ^ 1) != but && on_circ[v])
            return vw;
    }
    return 0;
}

pair<int, ll> getFurthest(int very_start) {
    int furt = very_start;
    ll furthest = 0LL;
    queue<pair<pair<int, int>, ll>> que;
    que.push({ { very_start, 0 }, 0LL });
    while (!que.empty()) {
        const int u = que.front().first.first;
        const int fa = que.front().first.second;
        const ll dis = que.front().second;
        que.pop();
        if (dis > furthest) furthest = dis, furt = u;
        for (int vw = mp.head[u]; vw; vw = mp.nodes[vw].nxt) {
            const int v = mp.nodes[vw].v, w = mp.nodes[vw].w;
            if (v == fa || on_circ[u] && on_circ[v]) continue;
            que.push({ { v, u }, dis + w });
        }
    }
    return { furt, furthest };
}

ll getDiameter(int very_start) {
    const int beg = getFurthest(very_start).first;
    return getFurthest(beg).second;
}

ll contOnCirc(int very_start) {
    if (circ[very_start].size() == 1)
        return getDiameter(very_start);
    ll rtn = 0LL;
    const int ln = circ[very_start].size();
    for (int i = 0; i < ln - 1; ++i)
        circ[very_start].push_back(circ[very_start][i]);
    deque<pair<int, ll>> que;
    ll wpres = 0LL;
    for (int i = 0, u = very_start; i < circ[very_start].size(); u = circ[very_start][i].first, ++i) {
        if (i < ln) rtn = max(rtn, getDiameter(u));
        const ll cur_tree = dfsOnTree(u, 0);
        while (!que.empty() && que.front().first <= i - ln)
            que.pop_front();
        if (!que.empty()) rtn = max(rtn, cur_tree + wpres + que.front().second);
        const ll nw_que = cur_tree - wpres;
        while (!que.empty() && que.back().second <= nw_que)
            que.pop_back();
        que.push_back({ i, nw_que });
        wpres += circ[very_start][i].second;
    }
    return rtn;
}

int main() {
    // type in your program here
    read(n);
    for (int u = 1, v, w; u <= n; ++u) {
        read(v), read(w);
        mp.add(u, v, w);
        mp.add(v, u, w);
    }
    for (int i = 1; i <= n; ++i) if (!vis[i]) construct(i, 0);
    initSt();
    memset(vis, 0, sizeof(vis));
    for (int i = 1; i <= n; ++i) if (!vis[i]) markDiff(i, 0);
    memset(vis, 0, sizeof(vis));
    for (int i = 1; i <= n; ++i) if (!vis[i]) findCirc(i, 0);
    memset(vis, 0, sizeof(vis));
    for (int i = 1; i <= n; ++i)
        if (!vis[i] && on_circ[i])
            for (int u = i, nxt, lst = 0; !lst || u != i; lst = nxt, u = mp.nodes[lst].v)
                nxt = findNxtOnCirc(u, lst), circ[i].push_back({ mp.nodes[nxt].v, mp.nodes[nxt].w }), vis[u] = true;
    ll ans = 0LL;
    for (int i = 1; i <= n; ++i)
        if (!circ[i].empty())
            ans += contOnCirc(i);
    printf("%lld", ans);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}