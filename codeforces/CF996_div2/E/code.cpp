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
        vector<pair<int, int>> ab(n + 1, make_pair(0, 0));
        for (int i = 1; i <= n; ++i)
            cin >> ab[i].first >> ab[i].second;
        std::sort(ab.begin() + 1, ab.end(), [](auto a, auto b) { return a.second < b.second; });

        ll sum_a = 0LL, sum_b = 0LL;
        for (int i = 1; i <= n; ++i)
            sum_a += ab[i].first,
            sum_b += ab[i].second;

        constexpr ll inf_ll = 0x7fffffffffffffffLL;
        ll ans = inf_ll;
        for (int i = 1; i <= n; ++i) {
            if (sum_b - ab[i].second >= sum_a) {
                const ll cur = 2LL * sum_a - ab[i].first;
                if (cur < ans)
                    ans = cur;
            }
        }

        cout << (ans == inf_ll ? -1 : ans) << '\n';
    }

    return 0;
}