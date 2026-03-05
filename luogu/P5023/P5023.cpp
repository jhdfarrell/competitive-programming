#include <bits/stdc++.h>
#define reg register
using namespace std;
typedef long long ll;

constexpr int maxm = 1000010;
constexpr int mod = 1000000007;
constexpr int mmod(const int x) {
    return x < mod ? x : x - mod < mod ? x - mod : x - mod - mod < mod ? x - mod - mod : x % mod;
}

int dp[maxm][1 << 6], con[maxm][1 << 6];

int main() {
    reg int n, m; cin >> n >> m;
    n -= 2;
    if (!~n) {
        int ans = 1;
        for (int i = 1; i <= m; ++i)
            ans = mmod(ans << 1);
        cout << ans;
        return 0;
    } else if (!n) {
        int ans = 4;
        for (int i = 1; i < m; ++i)
            ans = ans * 3LL % mod;
        cout << ans;
        return 0;
    } else if (m == 1) {
        int ans = 1;
        for (int i = 1; i <= n + 2; ++i)
            ans = mmod(ans << 1);
        cout << ans;
        return 0;
    }

    dp[m][0] = 4, con[m][0] = 2;
    for (reg int state = 1; state < (1 << n); ++state)
        dp[m][state] = dp[m][state - 1] + (state & 1 ? 2 : 4),
        con[m][state] = 2;
    for (reg int i = m - 1; i; --i) {
        con[i][0] = mmod(mmod(con[i + 1][0]) + con[i + 1][1]);
        for (reg int state = 1; state < (1 << n - 1); ++state)
            con[i][state] = mmod(
                mmod(con[i + 1][state << 1]) +
                mmod(con[i + 1][state << 1 | 1])
            );
        for (reg int state = 1 << n - 1; state < (1 << n); ++state)
            con[i][state] = mmod(mmod(
                mmod(con[i + 1][state << 1 & ~(1 << n)]) +
                mmod(con[i + 1][(state << 1 | 1) & ~(1 << n)])
            ) << 1);
        con[i + 1][0] = mmod(con[i + 1][0] << 1);
        for (reg int state = 1; state < (1 << n); ++state)
            con[i + 1][state] = mmod(con[i + 1][state - 1] + (con[i + 1][state] << (state & 1 ? 0 : 1)));

        dp[i][0] = con[i + 1][1];
        for (reg int state = 1; state < (1 << n - 1); ++state)
            dp[i][state] = con[i + 1][state << 1 | 1];
        for (reg int state = 1 << n - 1; state < (1 << n); ++state)
            dp[i][state] = mmod(
                dp[i + 1][(state << 1 | 1) & ~(1 << n)] +
                con[i + 1][(state << 1 | 1) & ~(1 << n)]
            );
        if (i > 1) {
            dp[i][0] = mmod(dp[i][0] << 1);
            for (reg int state = 1; state < (1 << n); ++state)
                dp[i][state] = mmod(dp[i][state - 1] + (state & 1 ? dp[i][state] : mmod(dp[i][state] << 1)));
        } else {
            for (reg int state = 1; state < (1 << n); ++state)
                dp[i][state] = mmod(dp[i][state - 1] + dp[i][state]);
        }
    }
    cout << (dp[1][(1 << n) - 1] << 1);

    return 0;
}