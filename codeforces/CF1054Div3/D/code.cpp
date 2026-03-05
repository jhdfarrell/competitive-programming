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
        int n;
        cin >> n;
        string str;
        cin >> str;
        str = " " + str;

        auto solve = [&n, &str]() {
            int cnt = 0;
            for (int i = 1; i <= n; ++i)
                if (str[i] == 'a')
                    ++cnt;

            // int mid_ind = (cnt + 1) / 2, ind_mid = 0;
            // for (int i = 1, cur = 0; i <= n; ++i) {
            //     if (str[i] == 'a')
            //         ++cur;;
            //     if (str[i] == 'a' && cur == mid_ind)
            //         ind_mid = i;
            // }

            // int rtn = 0;

            // for (int i = 1, cur = 0; i <= n; ++i) {
            //     if (str[i] == 'a') {
            //         ++cur;
            //         rtn += abs(ind_mid - i) - abs(cur - mid_ind);
            //     }
            // }

            vector<int> pres(n + 1, 0);
            for (int i = 1; i <= n; ++i) {
                pres[i] = pres[i - 1];
                if (str[i] == 'a')
                    pres[i] += i;
            }

            int rtn = 0x7fffffffffffffff;
            for (int i = 1, cur = 0; i <= n; ++i) {
                if (str[i] == 'b')
                    continue;
                ++cur;
                const int prev = cur - 1, post = cnt - cur;
                const int this_ans = i * (prev - post) - pres[i - 1] + pres[n] - pres[i] - (1 + prev) * prev / 2 - (1 + post) * post / 2;
                rtn = min(rtn, this_ans);
            }

            return rtn;
        };

        int ans;
        ans = solve();
        for (int i = 1; i <= n; ++i)
            str[i] = (str[i] == 'a' ? 'b' : 'a');
        int ans1 = solve();
        ans = min(ans, ans1);

        cout << ans << '\n';
    }

    return 0;
}