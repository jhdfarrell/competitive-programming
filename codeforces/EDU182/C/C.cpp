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

inline int binarySearchRt(int lt, int rt, function<bool(int)>&& check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int binarySearchLt(int lt, int rt, function<bool(int)>&& check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

constexpr int inf = 0x3f3f3f3f;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0), b(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i)
            cin >> b[i];

        constexpr int mod = 998244353, maxa = 1010;
        vector<pair<int, int>> dp(n + 1, make_pair(0, 0));

        dp[0] = make_pair(1, 0);
        for (int i = 1; i <= n; ++i) {
            if (a[i - 1] <= a[i] && b[i - 1] <= b[i])
                dp[i].first += dp[i - 1].first,
                dp[i].second += dp[i - 1].second;
            dp[i].first = dp[i].first % mod, dp[i].second = dp[i].second % mod;
            if (b[i - 1] <= a[i] && a[i - 1] <= b[i])
                dp[i].first += dp[i - 1].second,
                dp[i].second += dp[i - 1].first;
            dp[i].first = dp[i].first % mod, dp[i].second = dp[i].second % mod;
        }

        cout << (dp[n].first + dp[n].second) % mod << '\n';
    }

    return 0;
}