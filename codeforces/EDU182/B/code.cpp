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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        vector<int> app(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            ++app[a[i]];

        int left = 1, right = n;

        for (; left <= n && a[left] == left; ++left);
        for (; right >= 1 && a[right] == right; --right);

        if (app[0] == 1) {
            if (left <= n && a[left] == 0 && !app[left])
                ++left;
            else if (right >= 1 && a[right] == 0 && !app[right])
                --right;
        }

        for (; left <= n && a[left] == left; ++left);
        for (; right >= 1 && a[right] == right; --right);
        --left, ++right;

        if (left >= right) {
            cout << "0\n";
        } else {
            cout << right - left - 1 << '\n';
        }
    }

    return 0;
}