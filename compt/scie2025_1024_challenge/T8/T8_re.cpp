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

constexpr int maxn = 100010, maxm = 200010;

vector<int> V[maxn];

int n, a[maxn];

int dp[maxn][2];

bool vis[maxn];
void dfs(int u, int fa = 0) {
    assert(!vis[u]);
    vis[u] = true;
    dp[u][0] = (a[u] == 0);
    dp[u][1] = (a[u] == 1);
    for (int v : V[u]) {
        if (v == fa)
            continue;
        dfs(v, u);
        dp[u][0] += min(dp[v][0], dp[v][1] + 1);
        dp[u][1] += min(dp[v][1], dp[v][0] + 1);
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        V[u].push_back(v);
        V[v].push_back(u);
    }
    dfs(1);
    cout << min(dp[1][0], dp[1][1] + 1) << '\n';

    return 0;
}