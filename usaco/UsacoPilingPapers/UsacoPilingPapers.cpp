#include <iostream>
#include <string>
#include <vector>
#include <cstring>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
#endif

#ifndef TEST
#define DEBUG
#endif

typedef long long ll;
#define int ll

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 301;
constexpr int M = 1000000007;

int n, arr[maxn];
int dpA[maxn][19][19][3], dpB[maxn][19][19][3];
int finA[maxn][maxn][19][3], finB[maxn][maxn][19][3];
string A, B;

inline void preProcess(int dp[maxn][19][19][3], int fin[][maxn][19][3], string &cmp) {
    for (int st = 1; st <= n; ++st) {
        memset(dp, 0, sizeof(::dpA));
        for (int j = 1; j <= cmp.length(); ++j) {
            dp[st][j][j][0] = (arr[st] < cmp[j - 1] - '0') << 1;
            dp[st][j][j][1] = (arr[st] == cmp[j - 1] - '0') << 1;
            dp[st][j][j][2] = (arr[st] > cmp[j - 1] - '0') << 1;
        }
        for (int i = st; i <= n; ++i)
            for (int j = 1; j <= cmp.length(); ++j)
                for (int k = j; k <= cmp.length(); ++k) {
                    dp[i][j][k][0] = ((j == k && arr[i] < cmp[j - 1] - '0') << 1) + (((((dp[i - 1][j][k][0] + dp[i - 1][j][k - 1][0]) % M + (arr[i] < cmp[k - 1] - '0' ? dp[i - 1][j][k - 1][1] : 0)) % M) + (arr[i] == cmp[j - 1] - '0' ? dp[i - 1][j + 1][k][0] : 0)) % M + (arr[i] < cmp[j - 1] - '0' ? (dp[i - 1][j + 1][k][0] + dp[i - 1][j + 1][k][1]) % M + dp[i - 1][j + 1][k][2] : 0)) % M;
                    dp[i][j][k][1] = ((j == k && arr[i] == cmp[j - 1] - '0') << 1) + ((dp[i - 1][j][k][1] + (arr[i] == cmp[k - 1] - '0' ? dp[i - 1][j][k - 1][1] : 0)) % M + (arr[i] == cmp[j - 1] - '0' ? dp[i - 1][j + 1][k][1] : 0)) % M;
                    dp[i][j][k][2] = ((j == k && arr[i] > cmp[j - 1] - '0') << 1) + (((((dp[i - 1][j][k][2] + dp[i - 1][j][k - 1][2]) % M + (arr[i] > cmp[k - 1] - '0' ? dp[i - 1][j][k - 1][1] : 0)) % M) + (arr[i] == cmp[j - 1] - '0' ? dp[i - 1][j + 1][k][2] : 0)) % M + (arr[i] > cmp[j - 1] - '0' ? (dp[i - 1][j + 1][k][0] + dp[i - 1][j + 1][k][1]) % M + dp[i - 1][j + 1][k][2] : 0)) % M;
                }
        for (int i = st; i <= n; ++i)
            for (int j = 1; j <= cmp.length(); ++j)
                for (int k = 0; k < 3; ++k)
                    fin[st][i][j][k] = dp[i][1][j][k];
    }
}

signed main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> A >> B;
    for (int i = 1; i <= n; ++i)
        cin >> arr[i];
    preProcess(dpA, finA, A), preProcess(dpB, finB, B);
    int Q, l, r;
    cin >> Q;
    while (Q--) {
        cin >> l >> r;
        int ans = finB[l][r][B.length()][0] + finB[l][r][B.length()][1] - finA[l][r][A.length()][0] % M;
        for (int i = 1; i < B.length(); ++i)
            ans = (ans + ((finB[l][r][i][0] + finB[l][r][i][1]) % M + finB[l][r][i][2]) % M) % M;
        for (int i = 1; i < A.length(); ++i)
            ans = (ans - ((finA[l][r][i][0] + finA[l][r][i][1]) % M + finA[l][r][i][2]) % M) % M;
        ans = (ans + M) % M;
        cout << ans << '\n';
    }
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}