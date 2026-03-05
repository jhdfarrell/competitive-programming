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
        vector<int> p(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> p[i];

        vector<int> sm(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            sm[i] = sm[i - 1] + (i < n && p[i] < p[i + 1]);

        ll ans = 0LL;

        // for (int l = 1; l <= n; ++l) {
        //     for (int r = l; r <= n; ++r) {
        //         ans += (r - l + 1) - (sm[r - 1] - sm[l - 1]);
        //     }
        // }

        for (int ln = 1; ln <= n; ++ln)
            ans += (ll)ln * (n - ln + 1);
        for (int l = 1; l <= n; ++l)
            ans += (ll)sm[l - 1] * (n - l + 1);
        for (int r = 1; r <= n; ++r)
            ans -= (ll)sm[r - 1] * r;

        cout << ans << '\n';
    }

    return 0;
}