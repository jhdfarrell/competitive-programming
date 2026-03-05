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

constexpr int mod = 676767677;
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

        bool checked = true;
        for (int i = 2; i <= n; ++i)
            if (a[i] - a[i - 1] > 1 || a[i - 1] - a[i] > 1)
                checked = false;
        if (!checked) {
            cout << "0\n";
            continue;
        }

        vector<char> discovered(n + 1, 'U');
        for (int i = 2; i <= n; ++i) {
            if (a[i] == a[i - 1] + 1) {
                discovered[i] = 'L';
            } else if (a[i] == a[i - 1] - 1) {
                discovered[i] = 'R';
            } else {
                if (discovered[i - 1] != 'U')
                    discovered[i] = (discovered[i - 1] == 'L' ? 'R' : 'L');
            }
        }
        for (int i = n - 1; i >= 1; --i) {
            if (a[i] == a[i + 1] + 1) {
                discovered[i] = 'R';
            } else if (a[i] == a[i + 1] - 1) {
                discovered[i] = 'L';
            } else {
                if (discovered[i + 1] != 'U')
                    discovered[i] = (discovered[i + 1] == 'L' ? 'R' : 'L');
            }
        }

        vector<int> blocks;
        int ongoing = 0;
        for (int i = 1; i <= n; ++i) {
            if (discovered[i] == 'U') {
                ongoing += 1;
            } else {
                if (ongoing > 0)
                    blocks.push_back(ongoing);
                ongoing = 0;
            }
        }
        if (ongoing > 0)
            blocks.push_back(ongoing);

        --a[1];
        for (int i = 2; i <= n; ++i)
            a[1] -= (discovered[i] == 'R');
        if (discovered[1] == 'U')
            --blocks[0];

        int ans = 1, fixsum = 0, cnt = 0;
        for (int block : blocks) {
            if (block & 1) {
                ++cnt;
                fixsum += block / 2;
            } else {
                ans = ans * 2LL % mod;
                fixsum += block / 2;
            }
        }

        const int left = a[1] - fixsum;
        if (left < 0 || left > cnt) {
            cout << "0\n";
            continue;
        } else {
            // cnt choose left
            for (int i = cnt, j = 1; i >= cnt - left + 1; --i, ++j)
                ans = mmod((ll)ans * (i / j));
        }

        cout << ans << '\n';
    }

    return 0;
}