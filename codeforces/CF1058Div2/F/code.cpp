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
#define int ll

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

    constexpr int maxn = 400010;

    vector<int> f(maxn + 10, 0), g(maxn + 10, 0);
    f[0] = g[0] = 1;
    f[1] = 2, g[1] = 1;
    for (int i = 2; i < maxn; ++i) {
        f[i] = mmod(mmod(f[i - 2] * (i - 1)) + mmod(f[i - 1] * 2));
        g[i] = mmod(mmod(f[i - 2] * (i - 1)) + mmod(f[i - 1]));
    }

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 0; i <= n; ++i)
            cin >> a[i];

        if (a[0] == -1) {
            bool can = true;
            for (int i = 1; i <= n; ++i) {
                if (a[i] > n)
                    can = false;
                if (a[i] != -1 && a[i] != 0 && a[i] <= n) {
                    if (a[a[i]] != -1 && a[a[i]] != i)
                        can = false;
                    a[a[i]] = i;
                }
            }

            if (!can) {
                cout << "0\n";
                continue;
            }

            int cnt = 0;
            for (int i = 1; i <= n; ++i) {
                cnt += (a[i] == -1);
            }

            const int ans = (a[n] == -1 ? g[cnt] : f[cnt]);

            cout << ans << '\n';
        } else {

        }
    }

    return 0;
}