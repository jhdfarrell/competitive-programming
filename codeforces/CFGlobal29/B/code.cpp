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

        if (n == 1) {
            cout << "1 1\n";
            continue;
        } else if (n == 2) {
            cout << "1 2 1 2\n";
            continue;
        }

        int max_odd = (n - 1) / 2 * 2 + 1;
        int max_even = n / 2 * 2;
        vector<int> a(n * 2 + 1, 0);
        int ind = 0;

        if (max_odd > max_even) {
            a[++ind] = 1;
            for (int i = max_odd - 2; i >= 3; i -= 2)
                a[++ind] = i;
            a[++ind] = max_odd;
            for (int i = 1; i <= max_odd - 2; i += 2)
                a[++ind] = i;
            for (int i = max_even; i >= 2; i -= 2)
                a[++ind] = i;
            a[++ind] = max_odd;
            for (int i = 2; i <= max_even; i += 2)
                a[++ind] = i;
        } else {
            a[++ind] = 1;
            for (int i = max_even - 2; i >= 2; i -= 2)
                a[++ind] = i;
            a[++ind] = max_even;
            for (int i = 2; i <= max_even - 2; i += 2)
                a[++ind] = i;
            for (int i = max_odd; i >= 1; i -= 2)
                a[++ind] = i;
            a[++ind] = max_even;
            for (int i = 3; i <= max_odd; i += 2)
                a[++ind] = i;
        }

        for (int i = 1; i <= n * 2; ++i)
            cout << a[i] << ' ';
        cout << '\n';
    }
    return 0;
}