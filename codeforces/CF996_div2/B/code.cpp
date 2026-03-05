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
        vector<int> a(n + 1, 0), b(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i)
            cin >> b[i];

        int mx = 0, mx_id = 0;
        for (int i = 1; i <= n; ++i) {
            if (b[i] - a[i] > mx) {
                mx = b[i] - a[i];
                mx_id = i;
            }
        }

        bool ans = true;
        for (int i = 1; i <= n; ++i) {
            if (i == mx_id)
                continue;
            ans &= (a[i] - mx >= b[i]);
        }

        if (ans) {
            cout << "yes\n";
        } else {
            cout << "no\n";
        }
    }

    return 0;
}