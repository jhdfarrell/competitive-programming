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

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<int> avai(n + 1, 0);
        for (int i = 1; i <= k; ++i) {
            int inp;
            cin >> inp;
            avai[inp] = true;
        }

        if (m == 1) {
            cout << "1\n";
            continue;
        }

        int ans = 0;

        vector<vector<int>> dp(n + 1, vector<int>(1 << n, 0));
        vector<vector<int>> dp2(n + 1, vector<int>(1 << n, 0));
        for (int ln = 1; ln <= n; ++ln) {
            for (int st = 0; st < (1 << ln); ++st) {
                if (ln == 1) {
                    dp[ln][st] = st;
                } else if (ln == 2) {
                    dp[ln][st] = 0;
                    for (int ch = 0; ch < ln; ++ch) {
                        if (!avai[ch + 1])
                            continue;
                        const int del_st = ((st & (1 << ch) - 1) | ((st >> ch + 1) << ch));
                        if (dp[ln - 1][del_st]) {
                            dp[ln][st] = 1;
                            break;
                        }
                    }
                } else {
                    dp[ln][st] = 0;
                    for (int ch = 0; ch < ln; ++ch) {
                        if (!avai[ch + 1])
                            continue;
                        const int del_st = ((st & (1 << ch) - 1) | ((st >> ch + 1) << ch));
                        if (dp2[ln - 1][del_st]) {
                            dp[ln][st] = true;
                            break;
                        }
                    }
                }
                if (ln >= 2) {
                    dp2[ln][st] = true;
                    for (int ch = 0; ch < ln; ++ch) {
                        if (!avai[ch + 1])
                            continue;
                        const int del_st_oth = ((st & (1 << ch) - 1) | ((st >> ch + 1) << ch));
                        if (!dp[ln - 1][del_st_oth]) {
                            dp2[ln][st] = false;
                            break;
                        }
                    }
                }
            }
        }

        for (int st = 0; st < (1 << n); ++st) {
            if (dp[n][st])
                ans += 2;
            else
                ans += 1;
        }

        cout << ans << '\n';
    }

    return 0;
}