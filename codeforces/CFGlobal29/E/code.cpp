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

constexpr int lowbit(int x) { return x & -x; }

inline int popcount(int x) {
    int cnt = 0;
    for (; x; x -= lowbit(x))
        ++cnt;
    return cnt;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    constexpr int inf = 0x3fffffff;

    int T; cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        vector<int> b(q + 1, 0);
        for (int i = 1; i <= q; ++i)
            cin >> b[i];

        int all_or = 0;
        for (int i = 1; i <= n; ++i)
            all_or |= a[i];

        int cnt = 0;
        for (int i = 0; i <= 30; ++i)
            if (all_or >> i & 1)
                ++cnt;

        vector<int> ans(32, 0);
        for (int k = 0; k <= 31; ++k) {
            if (k <= cnt) {
                ans[k] = 0;
                continue;
            }

            vector<int> c = a;

            for (int i = 30, j = 1, cnt0 = 0; i >= 0; --i) {
                const int mask = (i == 30 ? 0b111111111111111111111111111111 : (1 << i + 1) - 1);
                int cur = 0;
                for (int p = 1; p <= n; ++p)
                    c[p] &= mask, cur |= c[p];

                if (!(cur >> i & 1))
                    ++cnt0;

                if (31 - cnt0 < k && !(cur >> i & 1)) {
                    int mx = 0, mx_id = 1;
                    for (int p = 1; p <= n; ++p)
                        if (c[p] >= mx)
                            mx = c[p], mx_id = p;
                    ans[k] += (1 << i) - mx;
                    c[mx_id] = 0;
                    --cnt0;
                }
            }
        }

        for (int i = 1; i <= q; ++i) {
            int k = 31;
            for (; k >= 0; --k)
                if (ans[k] <= b[i])
                    break;
            cout << k << '\n';
        }
    }

    return 0;
}