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
        int n, m;
        cin >> n >> m;
        string path_str;
        cin >> path_str;
        vector<vector<ll>> mp(n + 1, vector<ll>(m + 1, 0));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                cin >> mp[i][j];

        vector<ll> sum_row(n + 1, 0), sum_col(m + 1, 0);
        for (int r = 1; r <= n; ++r)
            for (int c = 1; c <= m; ++c)
                sum_row[r] += mp[r][c],
                sum_col[c] += mp[r][c];

        for (int i = 0, r = 1, c = 1; i < n + m - 1; ++i) {
            if (path_str[i] == 'D') {
                mp[r][c] = -sum_row[r];
                sum_col[c] += mp[r][c];
                ++r;
            } else {
                mp[r][c] = -sum_col[c];
                sum_row[r] += mp[r][c];
                ++c;
            }
        }

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j)
                cout << mp[i][j] << ' ';
            cout << '\n';
        }
    }

    return 0;
}