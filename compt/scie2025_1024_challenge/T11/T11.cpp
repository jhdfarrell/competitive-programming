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

constexpr int maxn = 210, maxk = 1010;
// constexpr int maxn = 21, maxk = 11;

int n, m, k;
int a[maxn][maxn];
int b[maxn][maxn];

constexpr int inf = 0x3fffffff;
int dp[maxn][maxk + maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m >> k;
    assert(n <= 200 && m <= 200 && k <= 1000);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            cin >> a[i][j];
            assert(a[i][j] <= 10000);
        }
    }

    for (int i = 1; i <= n; ++i) {
        int top = min(a[i][1], a[i][2]);
        b[i][1] = max(a[i][1], a[i][2]);
        for (int j = 3; j <= m; ++j) {
            b[i][j - 1] = max(top, a[i][j]);
            top = min(top, a[i][j]);
        }
        if (m > 1)
            b[i][m] = top;
        for (int j = 2; j <= m; ++j)
            b[i][j] += b[i][j - 1];
    }

    for (int i = 0; i <= n; ++i)
        for (int j = k + 1; j <= k + m; ++j)
            dp[i][j] = -inf;

    for (int i = 1; i <= n; ++i) {
        for (int p = 0; p <= k; ++p)
            dp[i][p] = dp[i - 1][p];
        for (int j = 1; j <= m; ++j) {
            for (int p = 0; p <= k; ++p) {
                dp[i][p] = max(dp[i][p], dp[i - 1][p + j] + b[i][j]);
            }
        }
    }

    cout << dp[n][0] << '\n';

    return 0;
}