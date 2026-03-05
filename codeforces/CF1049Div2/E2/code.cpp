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
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

inline int fstpow(int base, int pow) {
    int rtn = 1;
    while (pow) {
        if (pow & 1)
            rtn = mmod((ll)rtn * base);
        base = mmod((ll)base * base), pow >>= 1;
    }
    return rtn;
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

        vector<vector<int>> f(n + 1, vector<int>(1 << n, 0));
        vector<vector<int>> g(n + 1, vector<int>(1 << n, 0));
        vector<int> cnt(n + 1, 0);
        for (int ln = 1; ln <= n; ++ln) {
            for (int st = 0; st < (1 << ln); ++st) {
                // Easy Version 的 dp 转移
                if (ln == 1) {
                    f[ln][st] = st;
                    g[ln][st] = !st;
                } else {
                    f[ln][st] = 0;
                    for (int k = 0; k < ln; ++k) {
                        if (!avai[k + 1])
                            continue;
                        const int del_st = ((st & (1 << k) - 1) | ((st >> k + 1) << k));
                        if (!g[ln - 1][del_st]) {
                            f[ln][st] = 1;
                            break;
                        }
                    }

                    g[ln][st] = 0;
                    for (int k = 0; k < ln; ++k) {
                        if (!avai[k + 1])
                            continue;
                        const int del_st_oth = ((st & (1 << k) - 1) | ((st >> k + 1) << k));
                        if (!f[ln - 1][del_st_oth]) {
                            g[ln][st] = 1;
                            break;
                        }
                    }
                }

                // 题解里说的预处理
                if (ln == n) {
                    int p = 0;
                    for (int i = 0; i < n; ++i)
                        p += (st >> i & 1);
                    cnt[p] = mmod(cnt[p] + f[ln][st]);
                }
            }
        }

        for (int s = 1; s <= m; ++s)
            for (int i = 1; i <= n; ++i)
                // 贡献答案
                ans = mmod(ans + (ll)mmod((ll)fstpow(s - 1, n - i) * fstpow(m - s + 1, i)) * cnt[i]);

        cout << ans << '\n';
    }

    return 0;
}