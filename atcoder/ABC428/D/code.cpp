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

// constexpr int maxn = 700000000;

// ll squares[maxn + 10];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    auto sqrt = [](ll x) {
        ll lt = 1, rt = 0x7fffffff;
        while (lt <= rt) {
            const ll mid = lt + rt >> 1;
            if (mid * mid <= x)
                lt = mid + 1;
            else
                rt = mid - 1;
        }
        return lt - 1;
    };

    // for (int i = 1; i <= maxn; ++i)
    //     squares[i] = (ll)i * i;

    int T;
    cin >> T;
    while (T--) {
        ll a, b;
        cin >> a >> b;

        ll t = 1;
        while (t <= a)
            t *= 10LL;

        ll ans = 0LL;

        bool flag = true;
        while (true) {
            const ll low_b = (flag ? (ll)a * (t + 1) : (ll)a * t + t / 10 - 1);
            const ll hig_b = min((ll)a * (t + 1) + b, ((ll)a * t + (t - 1)));
            ans += sqrt(hig_b) - sqrt(low_b);

            if ((ll)a + b <= t - 1)
                break;
            t *= 10;
            flag = false;
        }

        cout << ans << '\n';
    }

    return 0;
}