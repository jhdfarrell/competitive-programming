/*
i love nfls!!!!!!!
-by huidong jin 25824
*/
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

// #define ONLINE_JUDGE

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

void read(int& x) {
    x = 0;
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        x = x * 10 + c - '0',
        c = getchar();
}

ll n;

constexpr int maxd = 8;
int cheat[maxd] = {
    0,  // d=0
    0,  // d=1
    0,  // d=2
    4,  // d=3 (four)
    4,  // d=4 (four)
    4,  // d=5 (four)
    6,  // d=6 (two+four)
    7,  // d=7 (two+four+one)
};

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    cin >> T;
    // T = 1000;
    // n = 0;
    while (T--) {
        cin >> n;
        // ++n;
        // if (n % 8 == 0)
        //     cout << '\n';
        // cout << n << ' ';

        ll quot = n / 8LL, rem = n % 8LL;

        if (rem == 7 && quot >= 1LL) {
            cout << quot * 4LL + cheat[rem] - 2LL << '\n';
        } else if (rem == 6 && quot >= 3LL) {
            cout << quot * 4LL + cheat[rem] - 1LL << '\n';
        } else {
            cout << quot * 4LL + cheat[rem] << '\n';
        }
    }

    return 0;
}


// # 6, 15, 19, 23