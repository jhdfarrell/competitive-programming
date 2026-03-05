#include <cstdio>
#include <algorithm>
#include <vector>
#include <unordered_map>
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

constexpr int maxn = 300010, mlg = 20, inf = 0x3f3f3f3f;

void read(int &rtn) {
    char c = getchar();
    rtn = 0;
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
}

int n, w[maxn], dep[maxn], st[mlg][maxn];
vector<int> V[maxn];
vector<pair<int, int>> diff_pos[maxn], diff_neg[maxn];

void construct(int x, int fa) {
    // dep[x] = dep[fa] + 1;
    // st[0][x] = fa;
    // for (int v : V[x]) {
    //     if (v == fa) continue;
    //     construct(v, x);
    // }
    queue<pair<int, int>> que;
    que.push({ x, fa });
    while (!que.empty()) {
        const int u = que.front().first, fa = que.front().second; que.pop();
        dep[u] = dep[fa] + 1, st[0][u] = fa;
        for (int v : V[u]) {
            if (v == fa) continue;
            que.push({ v, u });
        }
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

void contChain(int low, int up, int val, int weight, vector<pair<int, int>> rec[]) {
    rec[low].push_back({ val, weight });
    rec[st[0][up]].push_back({ val, -weight });
}

int ans[maxn];
int used_map_pool;
unordered_map<int, int> map_pool[maxn << 1], *map_pos[maxn], *map_neg[maxn];
void dfs(int x, int fa) {
    int mx = -1, mx_vind = -1;
    for (int v : V[x]) {
        if (v == fa) continue;
        dfs(v, x);
        if (int(map_pos[v]->size() + map_neg[v]->size()) > mx)
            mx = map_pos[v]->size() + map_neg[v]->size(), mx_vind = v;
    }
    if (fa && V[x].size() == 1 || !fa && V[x].empty())
        map_pos[x] = &map_pool[++used_map_pool], map_neg[x] = &map_pool[++used_map_pool];
    else {
        map_pos[x] = map_pos[mx_vind], map_neg[x] = map_neg[mx_vind];
        for (int v : V[x]) {
            if (v == fa || v == mx_vind)
                continue;
            for (auto it = map_pos[v]->begin(); it != map_pos[v]->end(); ++it)
                if (it->second != 0)
                    (*map_pos[x])[it->first] += it->second;
            for (auto it = map_neg[v]->begin(); it != map_neg[v]->end(); ++it)
                if (it->second != 0)
                    (*map_neg[x])[it->first] += it->second;
        }
    }
    sort(diff_pos[x].begin(), diff_pos[x].end());
    sort(diff_neg[x].begin(), diff_neg[x].end());
    int lst = -inf, cnt = 0;
    for (int i = 0; i < diff_pos[x].size(); ++i) {
        const auto &pd = diff_pos[x][i];
        if (pd.first != lst) {
            if (lst != -inf) (*map_pos[x])[lst + n] += cnt;
            lst = pd.first, cnt = pd.second;
        } else cnt += pd.second;
        if (i == diff_pos[x].size() - 1)
            (*map_pos[x])[lst + n] += cnt;
        // (*map_pos[x])[diff_pos[x][i].first + n] += diff_pos[x][i].second;
    }
    lst = -inf, cnt = 0;
    for (int i = 0; i < diff_neg[x].size(); ++i) {
        const auto &pd = diff_neg[x][i];
        if (pd.first != lst) {
            if (lst != -inf) (*map_neg[x])[lst + n] += cnt;
            lst = pd.first, cnt = pd.second;
        } else cnt += pd.second;
        if (i == diff_neg[x].size() - 1)
            (*map_neg[x])[lst + n] += cnt;
        // (*map_neg[x])[diff_neg[x][i].first + n] += diff_neg[x][i].second;
    }
    ans[x] = (*map_pos[x])[w[x] + dep[x] + n] + (*map_neg[x])[w[x] - dep[x] + n];
}

int main() {
    // type in your program here
    int m; read(n), read(m);
    for (int i = 1, u, v; i < n; ++i) {
        read(u), read(v);
        V[u].push_back(v);
        V[v].push_back(u);
    }
    construct(1, 0);
    initSt();
    for (int i = 1; i <= n; ++i)
        read(w[i]);
    for (int i = 1, u, v; i <= m; ++i) {
        read(u), read(v);
        const int lca = getLca(u, v);
        contChain(u, lca, dep[u], 1, diff_pos);
        contChain(v, lca, dep[u] + dep[v] - (dep[lca] << 1) - dep[v], 1, diff_neg);
        contChain(lca, lca, dep[u], -1, diff_pos);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}