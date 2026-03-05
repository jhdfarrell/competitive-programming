#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;
typedef long long ll;

constexpr int maxn = 35, maxm = 105, mod = 998244353;

int n, m, p, v[maxm];
int dp[maxm][maxn][maxn][maxn];

inline int popcount(int x) {
    int rtn = 0;
    for (; x; x -= x & -x)
        ++rtn;
    return rtn;
}

int C[maxn][maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    cin >> n >> m >> p;
    for (int i = 0; i <= n; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % mod;
    }
    for (int i = 0; i <= m; ++i)
        cin >> v[i];
    dp[0][0][0][0] = 1;
    for (int i = 0; i <= m; ++i) {
        for (int j = 0; j <= n; ++j) {
            for (int k = 0; k <= p; ++k) {
                for (int l = 0; l <= (n >> 1 | 1); ++l) {
                    // dp[i][j + 1][l + 1 & 1 ? k + 1 : k - 1][l + 1] += dp[i][j][k][l] * (ll)v[i] % mod * ll(n - j) % mod;
                    // dp[i + 1][j][k + (l >> 1 & 1 ? 1 : 0)][l >> 1] += dp[i][j][k][l];
                    if (!dp[i][j][k][l]) continue;
                    for (int t = 0, cur = 1; j + t <= n; ++t) {
                        const int ni = i + 1;
                        const int nj = j + t;
                        const int nk = k + (l + t & 1);
                        const int nl = l + t >> 1;
                        if(nk > p) continue;
                        dp[ni][nj][nk][nl] = (dp[ni][nj][nk][nl] + dp[i][j][k][l] * (ll)cur % mod * (ll)C[n - j][t] % mod) % mod;
                        cur = cur * (ll)v[i] % mod;
                    }
                }
            }
        }
    }
    int ans = 0;
    for (int k = 0; k <= p; ++k)
        for (int l = 0; l <= n; ++l)
            if (popcount(l) + k <= p)
                ans = (ans + dp[m + 1][n][k][l]) % mod;
    cout << ans;

    #ifndef ONLINE_JUDGE
    while (true);
    #endif

    return 0;
}