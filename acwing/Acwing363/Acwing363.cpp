#include <iostream>
#include <cstdio>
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

constexpr int maxn = 100010, maxm = 1000010;

struct Line {
    static int cnt, head[];
    static Line lines[];
    int v, nxt;
    static void add(int u, int v) {
        Line::lines[++cnt] = { v, head[u] };
        head[u] = cnt;
    }
} Line::lines[maxm];
int Line::cnt = 1, Line::head[maxn];

int n;

bool on_tree[maxm];
int cnt, fa[maxn], dfn[maxn], low[maxn], sz[maxn];
pair<int, int> tmp[maxn];
void tarjan(const int u, const int fr) {
    dfn[u] = low[u] = ++cnt;
    sz[u] = 1;
    for (int vw = Line::head[u]; vw; vw = Line::lines[vw].nxt) {
        const int v = Line::lines[vw].v;
        if (vw == (fr ^ 1)) {
            fa[u] = v;
            continue;
        }
        if (dfn[v])
            low[u] = min(low[u], dfn[v]);
        else on_tree[vw] = true, tarjan(v, vw), sz[u] += sz[v], low[u] = min(low[u], low[v]);
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int m;
    cin >> n >> m;
    for (int i = 1, u, v; i <= m; ++i) {
        cin >> u >> v;
        Line::add(u, v), Line::add(v, u);
    }
    tarjan(1, 0);
    for (int i = 1; i <= n; ++i) {
        ll ans = 0LL;
        int cnt_conn = 0;
        for (int vw = Line::head[i]; vw; vw = Line::lines[vw].nxt) {
            const int v = Line::lines[vw].v;
            if (!on_tree[vw]) continue;
            if (low[v] >= dfn[i])
                tmp[++cnt_conn] = { low[v], sz[v] };
            else tmp[++cnt_conn] = { -1, sz[v] };
        }
        tmp[++cnt_conn] = { 0, 1 };
        tmp[++cnt_conn] = { -1, sz[1] - sz[i] };
        sort(tmp + 1, tmp + cnt_conn + 1);
        tmp[cnt_conn + 1] = { -2, 0 };
        for (int j = 1, lst = -3, sum = 0; j <= cnt_conn + 1; ++j) {
            if (lst != tmp[j].first) {
                ans += ll(n - sum) * sum;
                lst = tmp[j].first, sum = tmp[j].second;
            } else sum += tmp[j].second;
        }
        cout << ans << '\n';
    }
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}