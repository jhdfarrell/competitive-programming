#include <iostream>
#include <cstdio>
#include <vector>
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

constexpr int maxn = 500010;

int dis[maxn], nxt[maxn], second[maxn];
vector<pair<int, int>> V[maxn];

int dfsFurthest(int x, int fa, int &fur_point, int &fur_dist) {
    int mx = 0;
    nxt[x] = second[x] = 0;
    for (auto &vw : V[x]) {
        const int v = vw.first, w = vw.second;
        if (v == fa) continue;
        dis[v] = dis[x] + w;
        const int mxv = dfsFurthest(v, x, fur_point, fur_dist);
        second[x] = max(second[x], second[v]);
        if (mxv + w >= mx) {
            second[x] = max(second[x], mx);
            mx = mxv + w;
            nxt[x] = v;
        } else second[x] = max(second[x], mxv + w);
    }
    if (dis[x] > fur_dist)
        fur_dist = dis[x], fur_point = x;
    return mx;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, s;
    cin >> n >> s;
    for (int i = 1, u, v, w; i < n; ++i)
        cin >> u >> v >> w, V[u].push_back({ v, w }), V[v].push_back({ u, w });
    int lt, lt_dis = 0;
    dis[1] = 0;
    dfsFurthest(1, 0, lt, lt_dis);
    int rt, rt_dis = 0;
    dis[lt] = 0;
    dfsFurthest(lt, 0, rt, rt_dis);
    int ans = rt_dis;
    for (int rp = lt, lp = lt; rp; rp = nxt[rp]) {
        while (dis[rp] - dis[lp] > s)
            lp = nxt[lp];
        ans = min(ans, max(max(dis[rt] - dis[rp], dis[lp]), second[nxt[lp]]));
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}