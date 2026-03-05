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

inline int binarySearchRt(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int binarySearchLt(int lt, int rt, function<bool(int)> &&check) {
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
    
    // ll cur = 0;
    // for (; cur <= 10000000000LL; cur += 7) {
    //     cout << cur << '\n';
    //     // bool flag = true;
    //     // int fst = cur % 7;
    //     // ll cpy = cur;
    //     // while (cpy) {
    //     //     if (cpy % 7 != fst) {
    //     //         flag = false;
    //     //         break;
    //     //     }
    //     //     cpy /= 7;
    //     // }
    //     // if (flag) {
    //     //     cout << cur << '\n';
    //     // }
    // }

    int T; cin >> T;
    while (T--) {
        ll n; int d;
        cin >> n >> d;
        int prod;
        if (n <= 9) {
            for (int j = 1; j < 10; j += 2) {
                prod = 1;
                for (int i = 2; i <= n; ++i)
                    prod *= i;
                ll cur = d % j;
                for (int k = 0; k < prod - 1; ++k) {
                    cur = (cur * 10 + d) % j;
                }
                if (!cur) cout << j << ' ';
            }
        } else {
            for (int j = 1; j < 10; j += 2) {
                ll cur = d % j;
                bool flag = false;
                for (int k = 0; k <= 100000; ++k) {
                    if (!cur) {
                        flag = true;
                        break;
                    }
                    cur = (cur * 10 + d) % j;
                }
                if (flag) {
                    cout << j << ' ';
                }
            }
        }
        cout << '\n';
    }

    return 0;
}