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
        int l, r;
        cin >> l >> r;
        const int n = r - l + 1;

        ll ans = 0LL;
        vector<int> p(n + 1, 0);

        map<int, int> ex;
        for (int i = l; i <= r; ++i) {
            for (int k = 30; ~k; --k) {
                ex[i >> k << k] += 1;
            }
        }

        for (int i = l; i <= r; ++i) {
            int cur_a = 0;
            for (int k = 30; ~k; --k) {
                const int pos = (i >> k & 1);
                if (!pos && ex[cur_a | 1 << k] || !ex[cur_a]) {
                    cur_a |= (1 << k);
                    --ex[cur_a];
                } else {
                    --ex[cur_a];
                }
            }
            ans += (cur_a | i);
            p[i - l + 1] = cur_a;
        }

        cout << ans << '\n';
        for (int i = 1; i <= n; ++i)
            cout << p[i] << ' ';
        cout << '\n';
    }

    return 0;
}