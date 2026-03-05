#include <iostream>
#include <cstdio>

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

constexpr int maxn = 353, maxm = 41;
constexpr short inf = 0x3fff;

short dp[maxn][maxm][maxm][maxm], score[maxn];

constexpr int max(const int a, const int b) { return a > b ? a : b; }
constexpr int max(const int a, const int b, const int c, const int d) {
    return max(max(a, b), max(c, d));
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int n, m, cnt[5] = { }, in_ind[5];
    
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> score[i];
    for (int i = 1, inp; i <= m; ++i)
        cin >> inp, ++cnt[inp];

    for (int i = 1; i <= 4; ++i)
        for (int j = 1; j <= 4 && cnt[i] >= cnt[j]; ++j)
            if (j == 4) for (int k = 1, ln = 0; k <= 4; ++k)
                if (i != k) in_ind[++ln] = k;
                else in_ind[4] = k;

    for (int i = 0; i < 4; ++i)
        for (int j = 0; j <= cnt[in_ind[1]]; ++j)
            for (int k = 0; k <= cnt[in_ind[2]]; ++k)
                for (int o = 0; o <= cnt[in_ind[3]]; ++o)
                    dp[i][j][k][o] = -inf;
    
    dp[3][0][0][0] = score[1];
    for (int i = 4; i <= n + 2; ++i) {
        for (int j = 0; j <= cnt[in_ind[1]]; ++j) {
            if (j * in_ind[1] > i - 3) break;
            for (int k = 0; k <= cnt[in_ind[2]]; ++k) {
                if (j * in_ind[1] + k * in_ind[2] > i - 3) break;
                for (int o = 0; o <= cnt[in_ind[3]]; ++o) {
                    if (j * in_ind[1] + k * in_ind[2] + o * in_ind[3] > i - 3) break;
                    const int np = i - j * in_ind[1] - k * in_ind[2] - o * in_ind[3] - 3;
                    const int p = np / in_ind[4];
                    if (p * in_ind[4] != np || p > cnt[in_ind[4]]) continue;

                    dp[i][j][k][o] = max(
                        dp[i - in_ind[1]][j - 1][k][o] + score[i - 2],
                        dp[i - in_ind[2]][j][k - 1][o] + score[i - 2],
                        dp[i - in_ind[3]][j][k][o - 1] + score[i - 2],
                        dp[i - in_ind[4]][j][k][o] + score[i - 2]
                    );
                    // if (debug) cout << i - 2 << ' ' << j << ',' << k << ',' << o << ',' << p << ' ' << dp[i][j][k][o] << '\n';
                }
            }
        }
    }

    int ans = 0;
    for (int j = 0; j <= cnt[in_ind[1]]; ++j)
        for (int k = 0; k <= cnt[in_ind[2]]; ++k)
            for (int o = 0; o <= cnt[in_ind[3]]; ++o)
                ans = max(dp[n + 2][j][k][o], ans);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}