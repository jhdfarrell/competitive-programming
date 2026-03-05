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

        bool all_same = true;
        for (int i = 2; i <= n; ++i)
            if (a[i - 1] != a[i])
                all_same = false;

        if (all_same) {
            if (n & 1) {
                cout << (a[1] - 1 == (n - 1) / 2 ? 2 : 0) << '\n';
            } else {
                cout << (a[1] - 1 == n / 2 || a[1] - 1 == (n - 1) / 2 ? 1 : 0) << '\n';
            }
        } else {
            bool checked = true;

            vector<char> discovered(n + 1, 'U');
            for (int i = 2; i <= n; ++i) {
                if (a[i] == a[i - 1] + 1) {
                    discovered[i] = 'L';
                    if (discovered[i - 1] == 'R')
                        checked = false;
                } else if (a[i] == a[i - 1] - 1) {
                    discovered[i] = 'R';
                    if (discovered[i - 1] == 'L')
                        checked = false;
                } else {
                    if (discovered[i - 1] != 'U')
                        discovered[i] = (discovered[i - 1] == 'L' ? 'R' : 'L');
                }
            }
            for (int i = n - 1; i >= 1; --i) {
                if (a[i] == a[i + 1] + 1) {
                    discovered[i] = 'R';
                    if (discovered[i + 1] == 'L')
                        checked = false;
                } else if (a[i] == a[i + 1] - 1) {
                    discovered[i] = 'L';
                    if (discovered[i + 1] == 'R')
                        checked = false;
                } else {
                    if (discovered[i + 1] != 'U')
                        discovered[i] = (discovered[i + 1] == 'L' ? 'R' : 'L');
                }
            }

            if (!checked) {
                cout << 0 << '\n';
                continue;
            }

            for (int i = 1; i <= n; ++i)
                assert(discovered[i] != 'U');

            int cnt = 1;
            for (int i = 2; i <= n; ++i)
                cnt += (discovered[i] == 'R');

            if (cnt == a[1])
                cout << 1 << '\n';
            else
                cout << 0 << '\n';
        }
    }

    return 0;
}