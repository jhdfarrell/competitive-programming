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
vector<int> C[maxn], D[maxn];
unordered_map<int, int> up[maxn];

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

int dep[maxn], fa[mlg][maxn], mn[mlg][maxn];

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

int lg2[maxn];

void init_st() {
    for (int i = 1; i <= n; ++i)
        mn[0][i] = C[i].size();
    for (int k = 1; k < lg2[n] + 2; ++k)
        for (int i = 1; i <= n; ++i)
            fa[k][i] = fa[k - 1][fa[k - 1][i]],
            mn[k][i] = min(mn[k - 1][i], mn[k - 1][fa[k - 1][i]]);
}

int jump(int u, int num) {
    if (num == 0)
        return u;
    for (int k = lg2[num]; num > 0; )
        u = fa[k][u],
        num -= (1 << k),
        k = lg2[num];
    return u;
}

int min_range(int u, int v) {
    if (dep[u] < dep[v])
        swap(u, v);
    const int k = lg2[dep[u] - dep[v] + 1];
    const int other_u = jump(u, dep[u] - dep[v] + 1 - (1 << k));
    const int rtn = min(mn[k][u], mn[k][other_u]);
    return rtn;
}

int getlca(int u, int v) {
    if (dep[u] < dep[v])
        swap(u, v);
    if (dep[u] != dep[v])
        for (int k = lg2[dep[u] - dep[v]]; dep[u] != dep[v]; )
            u = fa[k][u],
            k = lg2[dep[u] - dep[v]];
    if (u == v)
        return u;
    for (int k = lg2[dep[u]]; k >= 0; )
        if (fa[k][u] != fa[k][v])
            u = fa[k][u], v = fa[k][v],
            k = min(k - 1, lg2[dep[u] - 1]);
        else
            --k;
    return fa[0][u];
}

int dfs2ans[maxn];
void dfs2(int u, int fa, const vector<int>& cur) {
    vector<int> new_cur;
    for (int i = 0, j = 0; i < C[u].size() && j < cur.size(); ++i) {
        while (j < cur.size() && cur[j] < C[u][i])
            ++j;
        if (j < cur.size() && C[u][i] == cur[j])
            new_cur.push_back(cur[j]),
            ++j;
    }
    dfs2ans[u] = new_cur.size();

    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa)
            continue;
        dfs2(v, u, new_cur);
    }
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
        int b = 1;
        while (b * b <= s)
            ++b;
        --b;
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
        for (int i = 1; i <= q; ++i) {
            int u, v;
            cin >> u >> v;
            queries[i] = Query({ i, u, v, 0, 0, 0 });
        }

        dep[1] = 1;
        dfs(1);
        init_st();

        for (int i = 1; i <= q; ++i) {
            const int qid = queries[i].qid, u = queries[i].u, v = queries[i].v;
            queries[i].lca_uv = getlca(u, v);
            queries[i].ln = dep[u] + dep[v] - 2 * dep[queries[i].lca_uv];
        }

        for (int i = 1; i <= n; ++i) {
            vector<pair<int, int>> tmp;
            for (int c : C[i])
                tmp.push_back(make_pair(c, 1 + dep[i] - dep[up[i][c]]));
            sort(tmp.begin(), tmp.end(), [](auto a, auto b) { return a.second > b.second; });
            C[i].clear();
            C[i].reserve(tmp.size());
            D[i].reserve(tmp.size());
            for (auto p : tmp)
                C[i].push_back(p.first),
                D[i].push_back(p.second);
        }

        for (int i = 1; i <= n; ++i)
            up[i].rehash(C[i].size() * 256);

        map<pair<int, int>, int> records;
        vector<vector<int>> queries_id(n + 1, vector<int>());
        for (int i = 1; i <= q; ++i) {
            int qid = queries[i].qid, u = queries[i].u, v = queries[i].v, lca_uv = queries[i].lca_uv;

            if (records[make_pair(min(u, v), max(u, v))]) {
                queries[i].ans = records[make_pair(min(u, v), max(u, v))] - 1;
                continue;
            }

            int min_on_path_u = min_range(u, lca_uv), min_on_path_v = min_range(v, lca_uv);
            if (min_on_path_u > min_on_path_v) {
                swap(u, v);
                swap(min_on_path_u, min_on_path_v);
            }

            if (min_on_path_u > b) {
                queries_id[u].push_back(i);
                queries[i].ans = -1;
                continue;
            }

            int new_node = u;
            for (int k = lg2[dep[new_node] - dep[lca_uv]]; k >= 0; ) {
                const int nxt_node = fa[k][new_node];
                const int min_to_next = mn[k][new_node];
                assert(min_to_next >= min_on_path_u);
                if (min_to_next > min_on_path_u)
                    new_node = nxt_node,
                    k = min(lg2[dep[new_node] - dep[lca_uv]], k - 1);
                else
                    --k;
            }
            assert(dep[new_node] >= dep[lca_uv]);
            assert(C[new_node].size() == min_on_path_u);

            if (C[u].size() > C[v].size())
                swap(u, v);
            for (int j = 0; j < C[new_node].size(); ++j) {
                const int c = C[new_node][j], d = D[new_node][j];
                if (d < dep[new_node] - dep[lca_uv] + 1)
                    break;

                const int up_from_u = up[u][c];
                if (!(up_from_u && dep[up_from_u] <= dep[lca_uv]))
                    continue;

                const int up_from_v = up[v][c];
                if (up_from_v && dep[up_from_v] <= dep[lca_uv]) {
                    queries[i].ans += 1;
                }
            }

            records[make_pair(min(u, v), max(u, v))] = queries[i].ans + 1;
        }

        for (int i = 1; i <= n; ++i)
            sort(C[i].begin(), C[i].end());
        for (int i = 1; i <= n; ++i) {
            if (C[i].size() <= b || queries_id[i].empty())
                continue;
            dfs2(i, 0, C[i]);
            for (int qid : queries_id[i]) {
                const int u = queries[qid].u, v = queries[qid].v;
                queries[qid].ans = dfs2ans[u + v - i];
            }
        }

        for (int i = 1; i <= q; ++i) {
            assert(queries[i].ans != -1);
            cout << queries[i].ans << ' ';
        }
        cout << '\n';

        clear_map();
        for (int i = 1; i <= n; ++i) {
            C[i].clear();
            D[i].clear();
            up[i].clear();
            for (int k = 0; k < mlg; ++k)
                fa[k][i] = 0;
            dep[i] = 0;
        }
    }

    return 0;
}