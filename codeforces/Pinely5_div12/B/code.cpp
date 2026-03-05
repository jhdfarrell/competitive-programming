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
        vector<vector<int>> grid(n + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= n; ++i) {
            string str;
            cin >> str;
            for (int j = 1; j <= n; ++j) {
                grid[i][j] = (str[j - 1] == '#');
            }
        }

        bool ans = true;

        int cnt = 0;
        int fstrow = 0, fstcol = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                if (grid[i][j])
                    ++cnt;
                if (!fstrow && grid[i][j])
                    fstrow = i, fstcol = j;
            }

        if (cnt == 0) {
            cout << "yes\n";
            continue;
        }

        auto go_left = [&n, &grid](int x, int y) {
            int rtn = 0;
            while (x <= n && y <= n && y >= 1) {
                rtn += grid[x][y];
                if (x + 1 <= n)
                    rtn += grid[x + 1][y];
                ++x, --y;
            }
            return rtn;
        };

        auto go_right = [&n, &grid](int x, int y) {
            int rtn = 0;
            while (x <= n && y <= n && y >= 1) {
                rtn += grid[x][y];
                if (x + 1 <= n)
                    rtn += grid[x + 1][y];
                ++x, ++y;
            }
            return rtn;
        };

        // if (fstcol == n || !grid[fstrow][fstcol + 1]) {
        //     int tot = max(max(1 + go_left(fstrow, fstcol - 1), 1 + go_right(fstrow, fstcol + 1)), max(go_left(fstrow, fstcol), go_right(fstrow, fstcol)));
        //     ans = (tot == cnt);
        // } else {
        //     const int tot = max(go_left(fstrow, fstcol), go_right(fstrow, fstcol + 1));
        //     ans = (tot == cnt);
        // }
        ans = false;
        for (int i = 0; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                const int tot = max(go_right(i, j), go_left(i, j));
                if (tot == cnt) {
                    ans = true;
                    break;
                }
            }
            if (ans)
                break;
        }

        if (!ans) {
            if (cnt == 4 && fstcol < n && fstrow < n && grid[fstrow][fstcol + 1] && grid[fstrow + 1][fstcol] && grid[fstrow + 1][fstcol + 1]) {
                cout << "yes\n";
                continue;
            }
            cout << "no\n";
            continue;
        } else {
            cout << "yes\n";
            continue;
        }
    }

    return 0;
}