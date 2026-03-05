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
constexpr int maxn = 500010;
#else
constexpr int maxn = 110;
#endif

int fa[maxn];
vector<int> V[maxn];

void add(int u, int v) {
    V[u].push_back(v);
}

struct Node {
    int v, mx_dist, mx_id, up_mx_dist, up_mx_id;
} nodes[maxn];

Node dfs1(int u, int fa = 0) {
    int rtn_mx = 0, rtn_id = u;
    for (int v : V[u]) {
        if (v == fa)
            continue;
        const Node rtn = dfs1(v, u);
        if (rtn.mx_dist > rtn_mx || rtn.mx_dist == rtn_mx && rtn.mx_id > rtn_id)
            rtn_mx = rtn.mx_dist,
            rtn_id = rtn.mx_id;
    }

    nodes[u] = Node({ u, rtn_mx + 1, rtn_id, 0, 0 });
    return nodes[u];
}

int ans[maxn];

void dfs2(int u, int fa = 0, int mx_dist = 0, int mx_id = 1) {
    int ans_mx = mx_dist, ans_id = mx_id;

    vector<Node> vec;
    for (int v : V[u]) {
        if (v == fa)
            continue;
        vec.push_back(nodes[v]);

        if (vec.back().mx_dist > ans_mx || vec.back().mx_dist == ans_mx && vec.back().mx_id > ans_id)
            ans_mx = vec.back().mx_dist,
            ans_id = vec.back().mx_id;
    }

    ans[u] = ans_id;

    int cur_mx = 0, cur_id = 0;
    for (int i = 0; i < vec.size(); ++i) {
        vec[i].up_mx_dist = mx_dist;
        vec[i].up_mx_id = mx_id;

        if (cur_mx > vec[i].up_mx_dist || cur_mx == vec[i].up_mx_dist && cur_id > vec[i].up_mx_id)
            vec[i].up_mx_dist = cur_mx,
            vec[i].up_mx_id = cur_id;
        if (vec[i].mx_dist > cur_mx || vec[i].mx_dist == cur_mx && vec[i].mx_id > cur_id)
            cur_mx = vec[i].mx_dist,
            cur_id = vec[i].mx_id;
    }
    cur_mx = 0, cur_id = 0;
    for (int i = vec.size() - 1; i >= 0; --i) {
        if (cur_mx > vec[i].up_mx_dist || cur_mx == vec[i].up_mx_dist && cur_id > vec[i].up_mx_id)
            vec[i].up_mx_dist = cur_mx,
            vec[i].up_mx_id = cur_id;
        if (vec[i].mx_dist > cur_mx || vec[i].mx_dist == cur_mx && vec[i].mx_id > cur_id)
            cur_mx = vec[i].mx_dist,
            cur_id = vec[i].mx_id;
    }

    for (int i = 0; i < vec.size(); ++i) {
        const int v = vec[i].v;
        int v_mx_dist = vec[i].up_mx_dist + 1, v_mx_id = vec[i].up_mx_id;
        dfs2(v, u, v_mx_dist, v_mx_id);
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n;
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    dfs1(1);
    dfs2(1);

    for (int i = 1; i <= n; ++i)
        cout << ans[i] << '\n';
    cout << '\n';

    return 0;
}