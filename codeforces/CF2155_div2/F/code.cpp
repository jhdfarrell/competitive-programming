// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

#ifdef ONLINE_JUDGE
constexpr int maxn = 300010;
constexpr int mlg = 20;
#else
constexpr int maxn = 21, mlg = 6;
#endif

int n, k, s, q;
vector<int> C[maxn];
map<int, int> up[maxn];

struct Query {
    int qid, u, v, lca_uv, ln, ans;
} queries[maxn];

struct Edge {
    int u, v, nxt;
} edges[maxn * 2];
int cnt_edge = 1, head[maxn];
void clear_map() {
    for (int i = 1; i <= n; ++i)
        head[i] = 0;
    cnt_edge = 1;
}
void add(int u, int v) {
    edges[++cnt_edge] = { u, v, head[u] };
    head[u] = cnt_edge;
}

int dep[maxn], fa[mlg][maxn];
vector<int> colors[mlg][maxn];

void dfs(int u) {
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa[0][u])
            continue;
        fa[0][v] = u;
        dep[v] = dep[u] + 1;
        for (int c : C[v]) {
            if (up[u][c])
                up[v][c] = up[u][c];
        }
        dfs(v);
    }
}

void intersect(const vector<int> a, const vector<int> b, vector<int>& S) {
    for (int i = 0, j = 0; i < a.size() && j < b.size(); ++i) {
        while (j < b.size() && b[j] < a[i])
            ++j;
        if (a[i] == b[j])
            S.push_back(a[i]);
    }
}

vector<int> intersect_ref(const vector<int>& a, const vector<int>& b) {
    vector<int> rtn;
    for (int i = 0, j = 0; i < a.size() && j < b.size(); ++i) {
        while (j < b.size() && b[j] < a[i])
            ++j;
        if (a[i] == b[j])
            rtn.push_back(a[i]);
    }
    return rtn;
}

void init_st() {
    for (int i = 1; i <= n; ++i)
        colors[0][i] = C[i];
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= n; ++i)
            fa[k][i] = fa[k - 1][fa[k - 1][i]],
            colors[k][i] = intersect_ref(colors[k - 1][i], colors[k - 1][fa[k - 1][i]]);
}

int getlca(int u, int v) {
    if (dep[u] < dep[v])
        swap(u, v);
    for (int k = mlg - 1; k >= 0; --k)
        if (dep[u] - (1 << k) >= dep[v])
            u = fa[k][u];
    if (u == v)
        return u;
    for (int k = mlg - 1; k >= 0; --k)
        if (fa[k][u] != fa[k][v])
            u = fa[k][u], v = fa[k][v];
    const int lca = fa[0][u];
    return lca;
}

int lg2[maxn];

int jump(int u, int num) {
    if (num == 0)
        return u;
    for (int k = lg2[num]; k >= 0; --k)
        if ((1 << k) <= num)
            u = fa[k][u],
            num -= (1 << k);
    return u;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    lg2[1] = 0;
    for (int i = 2; i < maxn; ++i)
        lg2[i] = lg2[i >> 1] + 1;

    int T; cin >> T;
    while (T--) {
        cin >> n >> k >> s >> q;
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }
        for (int i = 1; i <= s; ++i) {
            int v, x;
            cin >> v >> x;
            C[v].push_back(x);
            up[v][x] = v;
        }
        for (int i = 1; i <= n; ++i)
            sort(C[i].begin(), C[i].end());
        for (int i = 1; i <= q; ++i) {
            int u, v;
            cin >> u >> v;
            queries[i] = Query({ i, u, v, 0, 0, 0 });
        }

        dep[1] = 1;
        dfs(1);
        init_st();

        // for (int i = 1; i <= n; ++i) {
        //     for (int j = 1; j <= n; ++j)
        //         cout << "lca: " << i << ' ' << j << ' ' << lca(i, j) << '\n';
        // }

        for (int i = 1; i <= q; ++i) {
            const int qid = queries[i].qid, u = queries[i].u, v = queries[i].v;
            queries[i].lca_uv = getlca(u, v);
            queries[i].ln = dep[u] + dep[v] - 2 * dep[queries[i].lca_uv];
        }

        map<pair<int, int>, int> records;
        for (int i = 1; i <= q; ++i) {
            int qid = queries[i].qid, u = queries[i].u, v = queries[i].v, lca_uv = queries[i].lca_uv;

            if (records[make_pair(u, v)]) {
                queries[i].ans = records[make_pair(u, v)] - 1;
                continue;
            }

            const int ku = lg2[dep[u] - dep[lca_uv] + 1], kv = lg2[dep[v] - dep[lca_uv] + 1];
            const vector<int>& Su = colors[ku][u], Su2 = colors[ku][jump(u, dep[u] - dep[lca_uv] + 1 - (1 << ku))];
            const vector<int>& Sv = colors[kv][v], Sv2 = colors[kv][jump(v, dep[v] - dep[lca_uv] + 1 - (1 << kv))];
            vector<int> S;
            intersect(intersect_ref(Su, Su2), intersect_ref(Sv, Sv2), S);

            for (int c : S) {
                const int up_from_u = up[u][c], up_from_v = up[v][c];
                if (up_from_u && dep[up_from_u] <= dep[lca_uv] && up_from_v && dep[up_from_v] <= dep[lca_uv]) {
                    queries[i].ans += 1;
                }
            }

            records[make_pair(u, v)] = records[make_pair(v, u)] = queries[i].ans + 1;
        }

        // sort(queries + 1, queries + q + 1, [](auto a, auto b) { return a.qid < b.qid; });
        for (int i = 1; i <= q; ++i)
            cout << queries[i].ans << ' ';
        cout << '\n';

        clear_map();
        for (int i = 1; i <= n; ++i) {
            C[i].clear();
            up[i].clear();
            for (int k = 0; k < mlg; ++k)
                fa[k][i] = 0;
            dep[i] = 0;
        }
    }

    return 0;
}