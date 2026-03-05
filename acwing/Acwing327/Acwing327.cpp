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

constexpr int maxn = 12, maxmaxs = 1 << 12, mod = 100000000;

bool allow[maxn];
int n, m, maxs, lst[maxmaxs], dp[maxmaxs];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    lst[0] = 1;
    cin >> n >> m;
    maxs = 1 << m;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j)
            cin >> allow[j];
        for (int s = 0; s < maxs; ++s) {
            dp[s] = 0;
            bool flag = false;
            for (int j = 0; !flag && j < m; ++j)
                if (j && (s & 1 << j) && (s & 1 << j - 1) || !allow[j] && s & 1 << j)
                    flag = true;
            if (flag)
                continue;
            for (int l = 0; l < maxs; ++l) {
                if ((s & ~l) == s) {
                    (dp[s] += lst[l]) %= mod;
                }
            }
        }
        for (int s = 0; s < maxs; ++s)
            lst[s] = dp[s];
    }
    int ans = 0;
    for (int i = 0; i < maxs; ++i)
        (ans += dp[i]) %= mod;
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}