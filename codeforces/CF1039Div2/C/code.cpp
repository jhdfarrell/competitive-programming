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

constexpr int inf = 0x3fffffff;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> b(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> b[i];

        bool ans = true;

        for (int i = 1, mn = inf; i <= n; ++i) {
            // int k;
            // for (k = 30; k >= 0; --k)
            //     if ((1 << k) <= b[i])
            //         break;

            // ans &= ((1 << k) <= mn);
            ans &= (mn * 2 - 1 >= b[i]);

            mn = min(mn, b[i]);
        }

        cout << (ans ? "yes\n" : "no\n");
    }

    return 0;
}