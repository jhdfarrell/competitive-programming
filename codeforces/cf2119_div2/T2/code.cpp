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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        ll px, py, qx, qy;
        cin >> px >> py >> qx >> qy;
        vector<ll> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        ll sum_a = 0LL;
        for (int i = 1; i <= n; ++i)
            sum_a += a[i];

        const ll dist = ll(qx - px) * (qx - px) + ll(qy - py) * (qy - py);

        if ((ll)sum_a * sum_a < dist) {
            cout << "no\n";
            continue;
        }

        sort(a.begin() + 1, a.end());
        ll cur_pos = 0LL;
        for (int i = n; i >= 1; --i) {
            if (cur_pos >= 0LL)
                cur_pos -= a[i];
            else
                cur_pos += a[i];
        }
        if (cur_pos < 0LL)
            cur_pos = -cur_pos;

        if ((ll)max(a[n] - (sum_a - a[n]), 0LL) * max(a[n] - (sum_a - a[n]), 0LL) <= dist) {
            cout << "yes\n";
            continue;
        } else {
            cout << "no\n";
            continue;
        }
    }

    return 0;
}