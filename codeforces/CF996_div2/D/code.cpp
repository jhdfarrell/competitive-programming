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
        int n, k, l;
        cin >> n >> k >> l;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        // vector<int> L(2, 0), R(2, 0);
        // L[1] = a[1], R[1] = a[1] + k;
        // for (int i = 2; i <= n; ++i) {
        //     if (R.back() >= a[i]) {
        //         R.back() = a[i] + k;
        //     } else {
        //         L.push_back(a[i]);
        //         R.push_back(a[i] + k);
        //     }
        // }
        // n = L.size() - 1;

        // int tm = 2 * L[1], pos = 2 * R[1];
        // for (int i = 2; i <= n; ++i) {
        //     if (pos >= 2 * l)
        //         break;
        //     tm = tm + (2 * L[i] - pos) / 2;
        //     pos = 2 * R[i] - tm;
        // }
        // if (pos < 2 * l)
        //     tm += (2 * l - pos) / 2;

        int tm = 2 * a[1], pos = 2 * k;
        for (int i = 2; i <= n; ++i) {
            if (pos >= 2 * l)
                break;
            if (a[i] - (tm + pos) / 2 >= 0) {
                tm += a[i] - (tm + pos) / 2;
                pos = 2 * a[i] - tm + 2 * k;
            } else {
                const int most_right = min(2 * a[i] + tm, pos);
                pos = most_right + 2 * k;
            }
        }
        if (pos < 2 * l)
            tm += (2 * l - pos);

        cout << tm << '\n';
    }

    return 0;
}