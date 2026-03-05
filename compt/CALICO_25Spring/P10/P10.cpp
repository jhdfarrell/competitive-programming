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

inline int binarySearchRt(int lt, int rt, function<bool(int)>&& check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int binarySearchLt(int lt, int rt, function<bool(int)>&& check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) rt = mid - 1;
        else lt = mid + 1;
    }
    return rt + 1;
}

constexpr int maxn = 100010;

int a[maxn], b[maxn], c[maxn], d[maxn];
ll pre_a[maxn], pre_b[maxn], pre_c[maxn], pre_d[maxn];
ll sum_a[maxn], sum_b[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
#define rep(i, l, r) for (int i = l; i <= r; ++i)
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, n) cin >> b[i];
        rep(i, 1, n) cin >> c[i];
        rep(i, 1, n) cin >> d[i];
        // rep(i, 1, n) a[i] = 1000000, b[i] = 1, c[i] = 1000000, d[i] = 0;
        rep(i, n + 1, n * 2)
            a[i] = b[i] = c[i] = d[i] = 0;
        rep(i, 1, n * 2) {
            pre_a[i] = pre_a[i - 1] + a[i];
            pre_b[i] = pre_b[i - 1] + b[i];
            pre_c[i] = pre_c[i - 1] + c[i];
            pre_d[i] = pre_d[i - 1] + d[i];
        }
        constexpr ll tms = 10000000LL;
        auto check = [n, k, tms](ll ans) {
            ll bst_sum_a = 0LL, bst_sum_b = 0LL;
            for (int i = 1; i <= n + k; ++i) {
                if (i - k >= 1) {
                    const ll new_sum_a = sum_a[i - k] - pre_a[i - k] - pre_c[i - k];
                    const ll new_sum_b = sum_b[i - k] - pre_d[i - k];
                    if (i == k + 1 || (__int128_t)tms * new_sum_a - (__int128_t)ans * new_sum_b >= (__int128_t)tms * bst_sum_a - (__int128_t)ans * bst_sum_b)
                        bst_sum_a = new_sum_a, bst_sum_b = new_sum_b;
                }
                if (i - k >= 1 && (__int128_t)tms * (pre_a[i] + pre_c[i] + bst_sum_a) - (__int128_t)ans * (pre_d[i] + bst_sum_b) >= (__int128_t)tms * (sum_a[i - 1] + a[i]) - (__int128_t)ans * (sum_b[i - 1] + b[i])) {
                    sum_a[i] = pre_a[i] + pre_c[i] + bst_sum_a;
                    sum_b[i] = pre_d[i] + bst_sum_b;
                } else {
                    sum_a[i] = sum_a[i - 1] + a[i];
                    sum_b[i] = sum_b[i - 1] + b[i];
                }
            }
            return (__int128_t)tms * sum_a[n + k] >= (__int128_t)ans * sum_b[n + k];
        };
        ll lt = 0LL * tms, rt = 2000000LL * tms;
        while (lt <= rt) {
            const ll mid = (lt + rt) >> 1LL;
            // cout << lt << ' ' << mid << ' ' << rt << '\n';
            if (check(mid))
                lt = mid + 1LL;
            else rt = mid - 1LL;
        }
        cout << fixed << setprecision(7) << (double)(lt - 1LL) / tms << '\n';
    }

    return 0;
}