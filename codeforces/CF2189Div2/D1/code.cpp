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
#define int ll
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

int gcd(int a, int b) {
    return !b ? a : gcd(b, a % b);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, c;
        cin >> n >> c;
        string str;
        cin >> str;
        str = " " + str;

        if (str[1] == '0' || str[n] == '0') {
            cout << -1 << '\n';
            continue;
        }

        bool invalid = false;

        int ans = 1;
        rep(i, 1, n - 1) {
            if (str[i] == '1') {
                ans = (ll)ans * 2LL % mod;
                c /= gcd(c, 2);
            } else {
                ans = (ll)ans * (i - 1) % mod;
                c /= gcd(c, i - 1);
            }

            if (c == 1) {
                invalid = true;
                break;
            }
        }

        if (invalid) {
            cout << "-1\n";
            continue;
        }

        ans = (ans % mod + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}