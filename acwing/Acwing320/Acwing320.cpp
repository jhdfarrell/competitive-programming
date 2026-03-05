#include <iostream>
#include <cstdio>
#include <algorithm>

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

int n, arr[maxn], dp[maxn][maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
        arr[n + i] = arr[i];
    }

    for (int len = 2; len <= n; ++len) {
        for (int l = 1; l <= n; ++l) {
            const int r = l + len - 1;
            for (int k = l; k < r; ++k) {
                dp[l][r] = max(dp[l][k] + dp[k + 1][r] + arr[l] * arr[k + 1] * arr[r + 1], dp[l][r]);
            }
        }
        for (int l = n + 1; l + len - 1 <= (n << 1); ++l) {
            const int r = l + len - 1;
            dp[l][r] = dp[l - n][r - n];
        }
    }
    
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = max(dp[i][n + i - 1], ans);
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}