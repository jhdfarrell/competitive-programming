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

constexpr int maxn = 210;

bool pre[maxn][maxn][maxn];
int n, n_block, blockes[maxn][2], nxt[maxn][maxn], dp[maxn][maxn][maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int T;
    cin >> T;
    for (int t = 1; t <= T; ++t) {
        cin >> n >> blockes[n_block = 1][0];
        for (int i = 1; i <= n; ++i)
            pre[0][i][0] = true;
        blockes[n_block][1] = 1;
        for (int i = 2, inp; i <= n; ++i) {
            cin >> inp;
            if (blockes[n_block][0] == inp)
                ++blockes[n_block][1];
            else {
                for (int j = 1; j <= n; ++j)
                    for (int k = 0; k <= n; ++k)
                        pre[n_block][j][k] = pre[n_block - 1][j][k];
                for (int k = blockes[n_block][1]; k <= n; ++k)
                    pre[n_block][blockes[n_block][0]][k] |= pre[n_block - 1][blockes[n_block][0]][k - blockes[n_block][1]];
            
                ++n_block;
                blockes[n_block][0] = inp;
                blockes[n_block][1] = 1;
            }
        }
        for (int j = 1; j <= n; ++j)
            for (int k = 1; k <= n; ++k)
                pre[n_block][j][k] = pre[n_block - 1][j][k];
        for (int k = 1; k <= n; ++k)
            if (k >= blockes[n_block][1])
                pre[n_block][blockes[n_block][0]][k] |= pre[n_block - 1][blockes[n_block][0]][k - blockes[n_block][1]];

        for (int i = 1; i <= n; ++i)
            nxt[n_block + 1][i] = n + 1;
        for (int i = n_block; i; --i) {
            for (int j = 1; j <= n; ++j)
                nxt[i][j] = nxt[i + 1][j];
            nxt[i][blockes[i][0]] = i;
        }
        
        for (int ln = 1; ln <= n_block; ++ln) {
            for (int l = 1; l <= n_block; ++l) {
                const int r = l + ln - 1;
                if (r > n_block) break;
                for (int st = 1; st <= n; ++st) {
                    if (!pre[l][blockes[l][0]][st])
                        continue;
                    dp[l][r][st] = st * st + dp[l + 1][r][blockes[l + 1][1]];
                    for (int k = nxt[l + 1][blockes[l][0]]; k <= r; k = nxt[k + 1][blockes[l][0]]) {
                        const int combined_size = st + blockes[k][1];
                        dp[l][r][st] = max(dp[l + 1][k - 1][blockes[l + 1][1]] + dp[k][r][combined_size], dp[l][r][st]);
                    }
                }
            }
        }
        cout << "Case " << t << ": " << dp[1][n_block][blockes[1][1]] << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}