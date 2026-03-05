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

constexpr int maxn = 5010, maxa = 65536;

int vis[maxa];
int arr[maxn], dp[maxn][2];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n;
    cin >> n;

    for (int i = 1; i <= n; ++i)
        cin >> arr[i];
    arr[++n] = 0;
    for (int i = 1; i <= n; ++i) {
        int mx = 0, sum = 1;
        for (int j = i - 1; j; --j) {
            if (arr[j] <= arr[i])
                continue;
            if (dp[j][0] > mx) {
                mx = dp[j][0];
                sum = dp[j][1];
                vis[arr[j]] = mx;
            } else if (dp[j][0] == mx && vis[arr[j]] != mx)
                sum += dp[j][1], vis[arr[j]] = mx;
        }
        for (int j = 1; j < i; ++j)
            vis[arr[j]] = 0;
        dp[i][0] = mx + 1, dp[i][1] = sum;
    }

    cout << dp[n][0] - 1 << ' ' << dp[n][1];

    #ifndef TEST
    while (true);
    #endif

    return 0;
}