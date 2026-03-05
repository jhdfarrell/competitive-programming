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
        int n, k;
        cin >> n >> k;
        vector<int> a(n + 1, 0), b(k + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= k; ++i)
            cin >> b[i];

        sort(a.begin() + 1, a.end());
        sort(b.begin() + 1, b.end());

        ll ans = 0LL;
        for (int i = n, j = 1; i >= 1; --i, ++j) {
            if (j <= k) {
                int p;
                for (p = i; p > i - b[j] + 1 && p >= 1; --p)
                    ans += a[p];
                i = p;
            } else {
                ans += a[i];
            }
        }

        cout << ans << '\n';
    }

    return 0;
}