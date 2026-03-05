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
        int n, k;
        cin >> n >> k;

        if (k == n * n - 1) {
            cout << "no\n";
            continue;
        } else {
            cout << "yes\n";
        }

        vector<vector<char>> ans(n + 1, vector<char>(n + 1, 0));

        int row = 1, col = 0, cnt = 0;
        while (++cnt <= k) {
            if (row & 1)
                ++col;
            else
                --col;

            if (col == n + 1)
                ++row, col = n,
                ans[row][col] = 'U';
            else if (col == 0)
                ++row, col = 1,
                ans[row][col] = 'U';
            else if (row & 1)
                ans[row][col] = 'L';
            else
                ans[row][col] = 'R';
        }

        cnt = 0;
        while (++cnt <= n * n - k) {
            if (row & 1)
                ++col;
            else
                --col;

            if (col == n + 1)
                // ans[row][n] = 'D',
                ++row, col = n;
            else if (col == 0)
                // ans[row][1] = 'D',
                ++row, col = 1;

            if (row & 1)
                ans[row][col] = 'R';
            else
                ans[row][col] = 'L';

            if (row < n) {
                if (row & 1)
                    ans[row][n] = 'D';
                else
                    ans[row][1] = 'D';
            }
        }

        if (k != n * n) {
            if (n & 1)
                ans[n][n] = 'L';
            else
                ans[n][1] = 'R';
        }

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j)
                cout << ans[i][j];
            cout << '\n';
        }
    }

    return 0;
}