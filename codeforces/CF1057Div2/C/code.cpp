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
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        unordered_map<int, int> app;
        for (int i = 1; i <= n; ++i)
            ++app[a[i]];

        sort(a.begin() + 1, a.end());
        const int ln = unique(a.begin() + 1, a.end()) - a.begin() - 1;

        ll sum_even = 0;
        int cnt = 0;
        for (int i = 1; i <= ln; ++i) {
            if (app[a[i]] & 1) {
                sum_even += (app[a[i]] - 1) * ll(a[i]);
                cnt += app[a[i]] - 1;
            } else {
                sum_even += app[a[i]] * ll(a[i]);
                cnt += app[a[i]];
            }
        }

        ll ans = 0LL;

        if (cnt >= 4)
            ans = max(ans, sum_even);

        if (cnt >= 2) {
            vector<int> b(1, 0);
            for (int i = 1; i <= ln; ++i)
                if (app[a[i]] & 1)
                    b.push_back(a[i]);
            sort(b.begin(), b.end());

            for (int i = 0, j = 0; i < b.size(); ++i) {
                while (j < b.size() && b[j] - b[i] < sum_even)
                    ++j;
                --j;

                if (i < j)
                    ans = max(ans, sum_even + b[i] + b[j]);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}