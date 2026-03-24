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

#define fi first
#define se second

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
        vector<pair<int, int>> a(3, make_pair(0, 0));
        a[0].se = 'R', a[1].se = 'G', a[2].se = 'B';
        cin >> a[0].fi >> a[1].fi >> a[2].fi;
        sort(a.begin(), a.end());

        int t0 = a[0].fi, t1 = a[1].fi, t2 = a[2].fi;
        const char c0 = a[0].se, c1 = a[1].se, c2 = a[2].se;

        auto check = [](string& ans) {
            for (int i = 0; i + 1 < ans.length(); ++i) {
                assert(ans[i] != ans[i + 1]);
            }
            for (int i = 0; i + 3 < ans.length(); ++i) {
                assert(ans[i] != ans[i + 3]);
            }
        };

        if (t0 == 0 && t1 == 0) {
            cout << c2 << '\n';
            continue;
        }

        if (t2 >= t0 + t1 - 1) {
            string ans = "";
            if (t2 >= t0 + t1)
                ans += c2, --t2;

            while (t0) {
                ans += c0, --t0;
                if (t2)
                    ans += c2, --t2;
            }

            while (t1) {
                ans += c1, --t1;
                if (t2)
                    ans += c2, --t2;
            }

            assert(t0 == 0 && t1 == 0 && t2 >= 0);

            cout << ans << '\n';
            check(ans);
            continue;
        }

        string ans = "";
        while (t0 > 0 && t2 < t0 + t1) {
            ans += c0, --t0;
            ans += c1, --t1;
        }

        if (t0 > 0) {
            ans += c2, --t2;

            while (t1) {
                ans += c1, --t1;
                if (t2)
                    ans += c2, --t2;
            }

            while (t0) {
                ans += c0, --t0;
                if (t2)
                    ans += c2, --t2;
            }

            assert(t0 == 0 && t1 == 0 && t2 == 0);
            //
        } else {
            while (t1 > 0) {
                ans += c2, --t2;
                ans += c1, --t1;
            }
        }

        assert(t0 >= 0 && t1 >= 0 && t2 >= 0);
        check(ans);
        cout << ans << '\n';
    }

    return 0;
}
