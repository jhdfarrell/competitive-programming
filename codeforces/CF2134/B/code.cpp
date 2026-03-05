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
        int n, k;
        cin >> n >> k;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        if (k == 1) {
            for (int i = 1; i <= n; ++i) {
                if (a[i] & 1) {
                    cout << a[i] + k << ' ';
                } else {
                    cout << a[i] << ' ';
                }
            }
            cout << '\n';
        } else if (k == 2) {
            for (int i = 1; i <= n; ++i) {
                if (a[i] % 3 == 0) {
                    cout << a[i] << ' ';
                } else if (a[i] % 3 == 1) {
                    cout << a[i] + k << ' ';
                } else {
                    cout << a[i] + k * 2 << ' ';
                }
            }
            cout << '\n';
        } else {
            for (int i = 1; i <= n; ++i) {
                const int left = (k - 1) - (a[i] % (k - 1));
                cout << a[i] + k * left << ' ';
            }
            cout << '\n';
        }
    }

    return 0;
}