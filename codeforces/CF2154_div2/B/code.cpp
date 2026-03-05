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

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        for (int i = 1, mx = 0; i <= n; ++i) {
            mx = max(mx, a[i]);
            if (!(i & 1))
                a[i] = mx;
        }

        int ans = 0;

        for (int i = 1; i <= n; i += 2) {
            if (i == 1)
                ans += max(0LL, a[i] - a[i + 1] + 1);
            else if (i == n)
                ans += max(0LL, a[i] - a[i - 1] + 1);
            else
                ans += max(0LL, max(a[i] - a[i - 1] + 1, a[i] - a[i + 1] + 1));
        }

        cout << ans << '\n';
    }

    return 0;
}