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
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        ll ans = max(((n & 1) ? n - 1 : n - 2), 0);

        ll ans_const = 0LL;
        for (int i = 1; i <= n; ++i) {
            if (i & 1)
                ans_const += a[i];
            else
                ans_const -= a[i];
        }

        ll max_neg = -0x3fffffffffffffffLL;
        for (int i = 1; i <= n; ++i) {
            if (i & 1) {
                ans = max(ans, max_neg + i - 2 * a[i]);
            } else {
                max_neg = max(max_neg, 2LL * a[i] - i);
            }
        }

        reverse(a.begin() + 1, a.end());
        max_neg = -0x3fffffff;
        for (int i = 1; i <= n; ++i) {
            if ((n & 1) && (i & 1) || !(n & 1) && !(i & 1)) {
                ans = max(ans, max_neg + i - 2 * a[i]);
            } else {
                max_neg = max(max_neg, 2LL * a[i] - i);
            }
        }

        cout << ans + ans_const << '\n';
    }

    return 0;
}