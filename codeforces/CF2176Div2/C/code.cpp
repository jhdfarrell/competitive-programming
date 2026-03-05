// #include <bits/stdc++.h>
#include <algorithm>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
// #define mp make_pair
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int mod = 1000000007;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];

        vector<int> odds(1, 0), evens(1, 0);
        int cnt_odd = 0, cnt_even = 0;
        sort(a.begin() + 1, a.end(), [](auto a, auto b) { return a > b; });
        rep(i, 1, n) {
            if (a[i] & 1)
                odds.push_back(a[i]), ++cnt_odd;
            else
                evens.push_back(a[i]), ++cnt_even;
        }

        ll sum_even = 0LL;
        rep(i, 1, cnt_even)
            sum_even += evens[i];

        vector<ll> pres_even(cnt_even + 1, 0LL);
        rep(i, 1, cnt_even)
            pres_even[i] = pres_even[i - 1] + evens[i];

        if (cnt_odd == 0) {
            rep(i, 1, n)
                cout << 0 << ' ';
            cout << '\n';
            continue;
        }

        const int ln = 1 + cnt_even;
        rep(i, 1, n) {
            ll ans;

            if (i < ln) {
                ans = odds[1] + pres_even[i - 1];
            } else if (i - ln & 1) {
                if (cnt_even == 0)
                    ans = 0LL;
                else if (i - ln > (cnt_odd - 1) / 2 * 2)
                    ans = 0LL;
                else
                    ans = odds[1] + pres_even[cnt_even - 1];
            } else {
                ans = odds[1] + sum_even;
            }

            cout << ans << ' ';
        }
        cout << "\n";
    }

    return 0;
}