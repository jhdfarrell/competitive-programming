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
        int n, q;
        cin >> n >> q;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        vector<pair<int, int>> queries(q + 1);
        for (int i = 1; i <= q; ++i)
            cin >> queries[i].first >> queries[i].second;

        unordered_map<int, vector<int>> mp;
        for (int i = 1; i <= n; ++i)
            mp[a[i]].push_back(i);

        auto check_ind = [&a, &mp](int pos, int val) {
            const int rtn = upper_bound(mp[val].begin(), mp[val].end(), pos) - mp[val].begin();
            return rtn;
        };

        for (int i = 1; i <= q; ++i) {
            const int l = queries[i].first, r = queries[i].second;
            vector<int> ans;
            unordered_map<int, bool> been;
            int sum = 0;
            for (int inst = 1, tot_inst = 1; inst <= 30 && tot_inst <= 50 && r - l + 1 - sum > (r - l + 1) / 3 && ans.size() < 3; ++inst, ++tot_inst) {
                const int rand_ind = l + (rand() % (r - l + 1));
                const int val = a[rand_ind];

                if (been[val]) {
                    --inst;
                    continue;
                }
                been[val] = true;

                const int hig_ind = check_ind(r, val), low_ind = check_ind(l - 1, val);
                const int occur = hig_ind - low_ind;

                if (occur > (r - l + 1) / 3) {
                    ans.push_back(val);
                }
                sum += occur;
            }

            if (ans.empty()) {
                cout << "-1\n";
                continue;
            }

            sort(ans.begin(), ans.end());
            for (int a : ans)
                cout << a << ' ';
            cout << '\n';
        }
    }

    return 0;
}