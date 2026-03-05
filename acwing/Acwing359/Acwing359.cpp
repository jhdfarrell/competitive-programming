#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>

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

constexpr int maxn = 1000010, inf = 0x3f3f3f3f;

int n, A[maxn];

struct Line {
    static int cnt, head[maxn];
    static Line lines[maxn];
    int v, nxt;
    static void add(int u, int v) {
        lines[++cnt] = { v, head[u] };
        head[u] = cnt;
    }
};
int Line::cnt, Line::head[maxn];
Line Line::lines[maxn];

int vis[maxn];
bool circ[maxn];
int dp[maxn][2];

void dfs(int u, bool spec, int beg) {
    vis[u] = true;
    int tot = 0, mx_sec = -inf;
    for (int vw = Line::head[u]; vw; vw = Line::lines[vw].nxt) {
        const int v = Line::lines[vw].v;
        if (v == beg) continue;
        dfs(v, spec, beg);
        tot += max(dp[v][0], dp[v][1]);
        mx_sec = max(mx_sec, dp[v][0] - max(dp[v][0], dp[v][1]));
    }
    dp[u][0] = tot, dp[u][1] = (spec && u == A[beg] ? tot + 1 : tot + mx_sec + 1);
}

void markCirc(int u, int beg) {
    circ[u] = true;
    if (A[u] != beg) markCirc(A[u], beg);
}
void dfsCirc(int u, int round) {
    vis[u] = round;
    for (int vw = Line::head[u]; vw; vw = Line::lines[vw].nxt) {
        const int v = Line::lines[vw].v;
        if (vis[v] == round) markCirc(v, v);
        else if (!vis[v]) dfsCirc(v, round);
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> A[i], Line::add(A[i], i);
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
            dfsCirc(i, i);
    memset(vis, 0, sizeof(vis));
    int tot = 0;
    for (int i = 1; i <= n; ++i) {
        if (vis[i] || !circ[i]) continue;
        dfs(i, false, i);
        int ans = dp[i][1];
        dfs(i, true, i);
        tot += max(ans, dp[i][0]);
    }
    cout << tot;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}