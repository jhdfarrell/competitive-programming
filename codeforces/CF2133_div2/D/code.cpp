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

        ll ans = 0LL;

        ans += a[1];
        for (int i = 2; i <= n; ++i) {
            --a[i];
            ans += a[i];
        }

        vector<int> suf(n + 2, 0);
        for (int i = n; i >= 1; --i)
            suf[i] = max(suf[i + 1], a[i]);

        for (int i = 4; i <= n; ++i) {
            if (1 < min(a[i], i - 2) && ((i == n || min(a[i], i - 2) >= min(a[i + 1], i - 1)) || (i <= n - 2 && min(a[i + 1], i - 1) < min(a[i + 2], i)))) {
                ans += 1 - min(a[i], i - 2);
                ++i;
            }
        }

        // for (int i = n, mx = 0; i >= 3; --i) {
        //     mx = max(mx, a[i]);
        //     if (1 < min(mx, i - 2) && mx >= min(i - 3, a[i - 1])) {
        //         // if (1 < min(mx, i - 2)) {
        //         ans += 1 - min(mx, i - 2);
        //         mx = 0;
        //         --i;
        //     }
        // }

        cout << ans << '\n';
    }

    return 0;
}