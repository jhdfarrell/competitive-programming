/*
i love nfls!!!!!!!
-by huidong jin 25824
*/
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

// #define ONLINE_JUDGE

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

void read(int& x) {
    x = 0;
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        x = x * 10 + c - '0',
        c = getchar();
}

constexpr int maxn = 1000010, maxm = 2000010;

int n;

struct Edge {
    int u, v, nxt;
} edges[maxm];
int cnt_edge = 1, head[maxn];
void add(int u, int v) {
    edges[++cnt_edge] = { u,v,head[u] };
    head[u] = cnt_edge;
}

int a[maxn];

int dp[maxn][2];

void dfs(const int u, const int fa) {
    dp[u][0] = (a[u] == 0);
    dp[u][1] = (a[u] == 1);
    for (int vw = head[u]; vw; vw = edges[vw].nxt) {
        const int v = edges[vw].v;
        if (v == fa)
            continue;
        dfs(v, u);
        dp[u][0] += min(dp[v][0], dp[v][1] + 1);
        dp[u][1] += min(dp[v][1], dp[v][0] + 1);
    }
}

signed main() {
    // #ifdef ONLINE_JUDGE
    //     ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    // #endif

    scanf("%d", &n);
    // n = 1000000;
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d%d", &u, &v);
        // u = i + 1, v = rand() % i + 1;
        add(u, v);
        add(v, u);
    }
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
        // a[i] = rand() % 2;
    }

    dfs(1, 0);
    printf("%d\n", min(dp[1][0], dp[1][1] + 1));

    return 0;
}