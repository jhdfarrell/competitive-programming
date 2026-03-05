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

        if (str[1] == '0' || str[n] == '0' || c == 1) {
            cout << -1 << '\n';
            continue;
        }
        str[1] = str[n] = '1';

        if (str[2] == '?')
            str[2] = '0';

        int ans = 1;
        rep(i, 1, n - 1) {
            if (str[i] == '?') {
                continue;
            }

            if (str[i] == '1') {
                ans = (ll)ans * 2LL % mod;
                c /= gcd(c, 2);
            } else if (str[i] == '0') {
                ans = (ll)ans * (i - 1) % mod;
                c /= gcd(c, i - 1);
            }

            if (c == 1) {
                break;
            }
        }

        if (c == 1) {
            cout << "-1\n";
            continue;
        }

        if (c != (c & -c)) {
            // is not power of 2
            rep(i, 3, n - 1) {
                if (str[i] != '?') {
                    continue;
                }

                str[i] = '0';
                ans = (ll)ans * 2LL % mod;
                c /= gcd(c, 2);
            }
        } else {
            int lgc = 0;
            for (int k = 0; (1LL << k) < c; ++k)
                ++lgc;

            int to_fill = 0;
            rep(i, 3, n - 1) {
                if (str[i] == '?')
                    ++to_fill;
            }

            // only even poses
            for (int i = 4; i <= n - 1; i += 2) {
                if (to_fill < lgc)
                    break;
                if (str[i] == '?') {
                    str[i] = '1';
                    ans = (ll)ans * (i - 1) % mod;
                    c /= gcd(c, i - 1);
                    --to_fill;
                }
            }

            if (to_fill >= lgc) {
                cout << "-1\n";
                continue;
            }

            rep(i, 3, n - 1) {
                if (str[i] == '?') {
                    str[i] = '0';
                    ans = (ll)ans * 2LL % mod;
                    c /= gcd(c, 2);
                }
            }
        }

        assert(c != 1);
        ans = (ans % mod + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}