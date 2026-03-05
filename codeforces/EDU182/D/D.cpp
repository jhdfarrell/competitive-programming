// #include <bits/stdc++.h>
#include <cstring>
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

constexpr int maxa = 200010;

int tree_arr[maxa];

constexpr int lowbit(int x) {
    return x & -x;
}

void add(int id, int x) {
    for (; id < maxa; id += lowbit(id))
        tree_arr[id] += x;
}

int ask(int id) {
    int sum = 0;
    for (; id; id -= lowbit(id))
        sum += tree_arr[id];
    return sum;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n, y;
        cin >> n >> y;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        memset(tree_arr, 0, sizeof(tree_arr));
        for (int i = 1; i <= n; ++i)
            add(a[i], 1);

        ll ans = -0x7fffffffffffffff;
        for (int x = 2; x < maxa; ++x) {
            const int max_quot = (maxa + x - 2) / x;
            ll cost = -(ll)y * n;
            for (int i = 1; i <= max_quot; ++i) {
                const int lower = x * (i - 1) + 1, upper = min(x * i, maxa - 1);
                const int orig_i = ask(i) - ask(i - 1);
                const int in_region = ask(upper) - ask(lower - 1);
                cost += (ll)i * in_region;
                cost += (ll)y * min(orig_i, in_region);
            }
            if (cost > ans)
                ans = cost;
        }

        cout << ans << '\n';
    }

    return 0;
}