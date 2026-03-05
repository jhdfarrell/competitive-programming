#include <iostream>
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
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

constexpr int maxn = 1000, maxl = 100 * maxn, mod = 0x7fffffff;

int n, dis[maxn + 1];
vector<pair<int, int>> V[maxn + 1];

void dijkstra() {
    memset(dis, 0x3f, sizeof(dis));
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> que;
    que.push({ 0, 1 }), dis[1] = 0;
    while (!que.empty()) {
        const int u = que.top().second, cur = que.top().first; que.pop();
        if (dis[u] != cur) continue;
        for (auto &v : V[u]) {
            if (dis[v.first] > cur + v.second) {
                que.push({ cur + v.second, v.first });
                dis[v.first] = cur + v.second;
            }
        }
    }
}

void prim(int &ans) {
    vector<bool> in_tree(n + 1, false);
    vector<pair<int, int>> to_tree(n + 1, { maxl + 1, 0 });
    in_tree[1] = true;
    for (auto &v : V[1])
        to_tree[v.first] = { v.second, 1 };
    for (int tree_sz = 1; tree_sz < n; ++tree_sz) {
        int nw, mn_w = maxl + 1;
        for (int v = 1; v <= n; ++v)
            if (!in_tree[v] && to_tree[v].first == dis[v] && dis[v] < mn_w)
                nw = v, mn_w = dis[v];
        in_tree[nw] = true, ans = (ll)ans * to_tree[nw].second % mod;
        for (auto &v : V[nw])
            if (dis[nw] + v.second < to_tree[v.first].first)
                to_tree[v.first] = { dis[nw] + v.second, 1 };
            else if (to_tree[nw].first + v.second == to_tree[v.first].first)
                ++to_tree[v.first].second;
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int m, u, v, w;
    cin >> n >> m;
    while (m--) {
        cin >> u >> v >> w;
        V[u].push_back({ v, w }), V[v].push_back({ u, w });
    }
    dijkstra();
    int ans = 1;
    prim(ans);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}