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

    int n;
    cin >> n;

    int invalid = 0;
    vector<int> left_minus_right(1, 0);

    for (int i = 1; i <= n; ++i) {
        int opt;
        cin >> opt;
        if (opt == 1) {
            string str;
            cin >> str;
            const char c = str[0];
            if (c == '(') {
                left_minus_right.push_back(left_minus_right.back() + 1);
            } else {
                left_minus_right.push_back(left_minus_right.back() - 1);
            }
            if (left_minus_right.back() < 0)
                ++invalid;
        } else {
            if (left_minus_right.back() < 0)
                --invalid;
            left_minus_right.pop_back();
        }
        cout << (invalid == 0 && left_minus_right.back() == 0 ? "Yes" : "No") << '\n';
    }

    return 0;
}