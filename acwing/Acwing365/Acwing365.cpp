#include <iostream>
#include <cstdio>
#include <vector>
#include <cstring>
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

constexpr int maxn = 1010, maxm = 1000010;

struct Map {
    struct Edge {
        int v, nxt;
    } edges[maxm << 1];
    int cnt = 1, head[maxn];
    void clear() {
        cnt = 1;
        memset(head, 0, sizeof(head));
    }
    void add(int u, int v) {
        edges[++cnt] = { v, head[u] };
        head[u] = cnt;
    }
} mp, tmp;

bool rup[maxn][maxn];
int n, cnt_div;
vector<int> divs[maxn];

int cur_dfn, stk_top, stk[maxn], dfn[maxn], low[maxn];
void tarjan(int u, int fr = 0) {
    dfn[u] = low[u] = ++cur_dfn;
    stk[++stk_top] = u;
    for (int vw = mp.head[u]; vw; vw = mp.edges[vw].nxt) {
        if (vw == (fr ^ 1)) continue;
        const int v = mp.edges[vw].v;
        if (dfn[v]) low[u] = min(low[u], dfn[v]);
        else {
            tarjan(v, vw);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                ++cnt_div;
                while (stk[stk_top] != v)
                    divs[cnt_div].push_back(stk[stk_top--]);
                divs[cnt_div].push_back(stk[stk_top--]);
                divs[cnt_div].push_back(u);
            }
        }
    }
}

bool in_odd_circ[maxn];
int col[maxn];
bool colorDfs(int u, const Map &mp, int fr = 0) {
    for (int vw = tmp.head[u]; vw; vw = tmp.edges[vw].nxt) {
        if (vw == (fr ^ 1)) continue;
        const int v = tmp.edges[vw].v;
        if (col[v] == col[u]) return true;
        else if (!col[v]) {
            col[v] = (col[u] ^ 1);
            if (colorDfs(v, mp, vw))
                return true;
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
    while (true) {
        int m; cin >> n >> m;
        if (!n && !m) return 0;
        mp.clear();
        memset(rup, 0, sizeof(rup));
        while (cnt_div) divs[cnt_div--].clear();
        memset(in_odd_circ, 0, sizeof(in_odd_circ));
        memset(dfn, 0, sizeof(dfn));
        for (int i = 1, u, v; i <= m; ++i) {
            cin >> u >> v;
            rup[u][v] = rup[v][u] = true;
        }
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j < i; ++j)
                if (!rup[i][j])
                    mp.add(i, j), mp.add(j, i);
        for (int i = 1; i <= n; ++i) {
            if (!dfn[i]) {
                cur_dfn = 0, stk_top = 0;
                if (mp.head[i]) tarjan(i);
                else divs[++cnt_div].push_back(i);
            }
        }
        for (int i = 1; i <= cnt_div; ++i) {
            memset(col, 0, sizeof(col));
            tmp.clear();
            for (int a : divs[i])
                for (int b : divs[i])
                    if (!rup[a][b] && a > b)
                        tmp.add(a, b), tmp.add(b, a);
            col[divs[i][0]] = 2;
            if (colorDfs(divs[i][0], tmp))
                for (int a : divs[i])
                    in_odd_circ[a] = true;
        }
        int ans = 0;
        for (int i = 1; i <= n; ++i)
            ans += !(in_odd_circ[i]);
        cout << ans << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}