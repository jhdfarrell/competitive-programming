#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>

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

constexpr int maxn = 100010, mlg = 18;
constexpr ll inf = 0x3f3f3f3f3f3f3f3f;

int n, fa[maxn], dep[maxn], st_fa[mlg][maxn], st_mx[mlg][maxn], st_sc[mlg][maxn];
ll mn_tree, ans;
vector<pair<int, int>> V[maxn], extra[maxn];

int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}

void constructMst(int x, int fa) {
    stack<pair<pair<int, int>, int>> stk;
    stk.push({ {x, fa}, 0 });
    while (!stk.empty()) {
        const int u = stk.top().first.first, fa = stk.top().first.second;
        int &i = stk.top().second;
        if (!i) st_fa[0][u] = fa, dep[u] = dep[fa] + 1;
        if (fa && V[u][i].first == fa) ++i;
        if (i == V[u].size()) stk.pop();
        else {
            const int v = V[u][i].first, w = V[u][i].second;
            stk.push({ {v, u}, 0 }), st_mx[0][v] = w;
            ++i;
        }
    }
}

void updateMax(int mx_t, int sc_t, int &mx, int &sc) {
    if (mx_t > mx) sc = max(mx, sc_t), mx = mx_t;
    else if (mx_t == mx) sc = max(sc, sc_t);
    else sc = max(sc, mx_t);
}

void initSt() {
    for (int k = 1; k < mlg; ++k) {
        for (int i = 1; i <= n; ++i) {
            const int fa = st_fa[k - 1][i];
            st_fa[k][i] = st_fa[k - 1][fa];
            updateMax(st_mx[k - 1][i], st_sc[k - 1][i], st_mx[k][i], st_sc[k][i]);
            updateMax(st_mx[k - 1][fa], st_sc[k - 1][fa], st_mx[k][i], st_sc[k][i]);
        }
    }
}

pair<int, int> getMax(int x, int y) {
    if (dep[x] < dep[y])
        swap(x, y);
    int mx = 0, mx_sec = 0;
    for (int k = mlg - 1; ~k; --k)
        if (dep[st_fa[k][x]] >= dep[y])
            updateMax(st_mx[k][x], st_sc[k][x], mx, mx_sec),
            x = st_fa[k][x];
    if (x == y) return { mx, mx_sec };
    for (int k = mlg - 1; ~k; --k)
        if (st_fa[k][x] != st_fa[k][y])
            updateMax(st_mx[k][x], st_sc[k][x], mx, mx_sec),
            updateMax(st_mx[k][y], st_sc[k][y], mx, mx_sec),
            x = st_fa[k][x], y = st_fa[k][y];
    updateMax(st_mx[0][x], st_sc[0][x], mx, mx_sec);
    updateMax(st_mx[0][y], st_sc[0][y], mx, mx_sec);
    return { mx, mx_sec };
}

void secondMst(int x, int fa) {
    stack<pair<pair<int, int>, int>> stk;
    stk.push({ {x, fa}, 0 });
    while (!stk.empty()) {
        const int u = stk.top().first.first, fa = stk.top().first.second;
        int &i = stk.top().second;
        if (!i) {
            for (auto &vw : extra[u]) {
                const int v = vw.first, w = vw.second;
                if (u == v) continue;
                const pair<int, int> mx_circ = getMax(u, v);
                if (w > mx_circ.first)
                    ans = min(ans, mn_tree + w - mx_circ.first);
                else if (mx_circ.second)
                    ans = min(ans, mn_tree + w - mx_circ.second);
            }
        }
        if (fa && V[u][i].first == fa) ++i;
        if (i == V[u].size()) stk.pop();
        else {
            const int v = V[u][i].first, w = V[u][i].second;
            stk.push({ {v, u}, 0 }), st_mx[0][v] = w;
            ++i;
        }
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int m; cin >> n >> m;
    priority_queue<pair<int, pair<int, int>>,
        vector<pair<int, pair<int, int>>>,
        greater<pair<int, pair<int, int>>>>
    que;
    for (int i = 1; i <= n; ++i) fa[i] = i;
    for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w;
        que.push({ w, {u, v} });
    }
    while (!que.empty()) {
        const int u = que.top().second.first, v = que.top().second.second, w = que.top().first; que.pop();
        if (find(u) != find(v)) {
            fa[find(u)] = find(v);
            V[u].push_back({ v, w }), V[v].push_back({ u, w });
            mn_tree += w;
        } else extra[u].push_back({ v, w });
    }
    constructMst(1, 0);
    initSt();
    ans = inf;
    secondMst(1, 0);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}