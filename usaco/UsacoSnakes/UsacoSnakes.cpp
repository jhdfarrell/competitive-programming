#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
#define FIO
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

constexpr int maxn = 401;

int cst[maxn], sort_cst[maxn];
int dp_min[maxn][maxn];
vector<int> dp[maxn][maxn]; // dp[groups][number of changing][updated size]

int main() {

    #ifdef FIO
    constexpr char *READ_FILE_NAME = "snakes.in";
    constexpr char *WRITE_FILE_NAME = "snakes.out";
    FILE *READ_FILE = freopen("snakes.in", "r", stdin);
    FILE *WRITE_FILE = freopen("snakes.out", "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, s;

    cin >> n >> s;
    for (int i = 1; i <= n; ++i) {
        cin >> cst[i];
        sort_cst[i] = cst[i];
    }

    sort(sort_cst + 1, sort_cst + n + 1);
    int diff_n = unique(sort_cst + 1, sort_cst + n + 1) - sort_cst - 1;

    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= s; ++j) {
            dp[i][j].resize(diff_n + 1);
            for (int k = 0; k <= diff_n; ++k)
                dp[i][j][k] = 0x3f3f3f3f;
        }
    }

    memset(dp_min, 0x3f, sizeof(dp_min));
    for (int k = 1; k <= diff_n; ++k)
        dp[0][0][k] = 0;
    dp_min[0][0] = 0;

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= s; ++j) {
            for (int k = 1; k <= diff_n; ++k)
                if (sort_cst[k] >= cst[i])
                    dp[i][j][k] = dp[i - 1][j][k] + sort_cst[k] - cst[i];
            if (j) for (int k = 1; k <= diff_n; ++k)
                if (sort_cst[k] >= cst[i])
                    dp[i][j][k] = min(dp[i][j][k], dp_min[i - 1][j - 1] + sort_cst[k] - cst[i]);
            for (int k = 0; k <= diff_n; ++k) {
                dp_min[i][j] = min(dp_min[i][j], dp[i][j][k]);
                if(debug) cout << '\n' << i << ' ' << j << ' ' << k << ' ' << dp[i][j][k];
            }
        }
    }

    int ans = 0x7fffffff;
    for (int j = 0; j <= s; ++j)
        ans = min(ans, dp_min[n][j]);
    if (debug)
        cout << '\n';
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}