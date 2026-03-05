#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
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
typedef std::pair<int, int> pii;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200010;

int n;
ll disA[maxn], disB[maxn];
vector<pii> V[maxn];

struct QueNode {
    int u, sz;
    ll dis;
};
pair<int, int> lst[maxn];
QueNode bfs(const int source, ll dises[]) {
    QueNode rtn = { 0, 0, -1LL };
    queue<QueNode> que;
    que.push({ source, 0, 0LL });
    lst[source] = { 0, 0 };
    while (!que.empty()) {
        const int u = que.front().u;
        const int sz = que.front().sz;
        const ll dis = que.front().dis;
        que.pop();
        dises[u] = dis;
        for (auto &vw : V[u]) {
            const int v = vw.first, w = vw.second;
            if (v == lst[u].first) continue;
            que.push({ v, sz + 1, dis + w });
            lst[v] = { u, w };
            if (dis + w > rtn.dis) rtn = { v, sz + 1, dis + w };
        }
    }
    return rtn;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> n; ++n;
    for (int i = 1, u, v, w; i < n; ++i) {
        cin >> u >> v >> w;
        V[u].push_back({ v, w });
        V[v].push_back({ u, w });
    }
    const QueNode A = bfs(1, disA);
    const QueNode B = bfs(A.u, disA);
    bfs(B.u, disB);
    ll ans = 0LL;
    for (int k = 1; k <= n; ++k)
        ans = max(min(disA[k], disB[k]), ans);
    cout << ans + B.dis;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}