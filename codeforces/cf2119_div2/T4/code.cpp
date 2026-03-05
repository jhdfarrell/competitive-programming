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
#define int ll

// #define ONLINE_JUDGE

int mod = 1000000007;
inline int mmod(const int x) {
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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        mod = m;

        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        dp[1][0] = 1, dp[1][1] = 1;
        for (int i = 2; i <= n; ++i) {
            dp[i][0] = mmod(dp[i - 1][0] * i);
            for (int j = 1; j <= i; ++j) {
                dp[i][j] = mmod(mmod(dp[i - 1][j] * i) + dp[i - 1][j - 1] + dp[i - 1][j - 1] * (i - j));
            }
        }

        int ans = 0;
        for (int j = 0; j <= n; ++j)
            ans = mmod(ans + dp[n][j]);
        cout << ans << '\n';
    }

    return 0;
}