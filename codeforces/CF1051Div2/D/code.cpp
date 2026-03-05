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
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int lowbit(int x) { return x & -x; }

struct FenwickTree {
    int n, m;
    vector<vector<int>> arr;
    FenwickTree(int n, int m) : n(n + 1), m(m + 1) {
        arr.resize(n + 2, vector<int>(m + 2, 0));
    }
    void add(int hig_i, int hig_j, int v) {
        ++hig_i, ++hig_j;
        for (int i = hig_i; i <= n; i += lowbit(i))
            for (int j = hig_j; j <= m; j += lowbit(j))
                arr[i][j] = mmod(arr[i][j] + v);
    }
    int sum(int hig_i, int hig_j) {
        ++hig_i, ++hig_j;
        int sum = 0;
        for (int i = hig_i; i; i -= lowbit(i))
            for (int j = hig_j; j; j -= lowbit(j))
                sum = mmod(sum + arr[i][j]);
        return sum;
    }
    int sum(int low_i, int hig_i, int low_j, int hig_j) {
        return mmod(sum(hig_i, hig_j) - sum(low_i - 1, hig_j) - sum(hig_i, low_j - 1) + sum(low_i - 1, low_j - 1));
    }
};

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

        // vector<vector<int>> f(n + 1, vector<int>(n + 1, 0));
        // f[1][0] = 1;
        // for (int i = 1; i <= n; ++i) {
        //     for (int j = n; j >= 1; --j) {
        //         for (int k = j - 1; k >= 0; --k) {
        //             if (a[i] >= j)
        //                 f[a[i]][k] = mmod(f[a[i]][k] + f[j][k]);
        //             if (j > a[i] && a[i] >= k)
        //                 f[j][a[i]] = mmod(f[j][a[i]] + f[j][k]);
        //         }
        //     }
        // }
        FenwickTree f(n, n);
        f.add(1, 0, 1);
        for (int i = 1; i <= n; ++i) {
            vector<int> add_by_k(n + 1, 0);
            for (int k = a[i] - 1; k >= 0; --k) {
                const int asked = f.sum(k + 1, a[i], k, k);
                // f.add(a[i], k, asked);
                add_by_k[k] = asked;
            }
            vector<int> add_by_j(n + 1, 0);
            for (int j = n; j > a[i]; --j) {
                const int asked = f.sum(j, j, 0, a[i]);
                // f.add(j, a[i], asked);
                add_by_j[j] = asked;
            }

            for (int k = a[i] - 1; k >= 0; --k) {
                f.add(a[i], k, add_by_k[k]);
            }
            for (int j = n; j > a[i]; --j) {
                f.add(j, a[i], add_by_j[j]);
            }
        }

        int ans = f.sum(1, n, 0, n);

        cout << ans << '\n';
    }

    return 0;
}