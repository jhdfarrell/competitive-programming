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

void solve(int lft) {
    if (lft == 0)
        return;
    auto check = [lft](int x) {
        return (ll)x * x <= lft;
    };
    int x = binarySearchRt(1, lft, check);
    for (int i = 0; i < x; ++i)
        cout << 'u';
    cout << 'w';
    for (int i = 0; i < x; ++i)
        cout << 'u';
    for (int i = 0; i < lft - x * x; ++i)
        cout << 'u';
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
        solve(n);
        cout << '\n';
    }

    return 0;
}