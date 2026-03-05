// #include <bits/stdc++.h>
#include <algorithm>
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
typedef long double ldoub;
// #define int ll
// #define doble ldoub
#define mp make_pair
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
        vector<vector<int>> c(n + 1, vector<int>(3, 0));
        rep(i, 1, n) {
            cin >> c[i][0] >> c[i][1] >> c[i][2];
        }

        auto calc = [&](double x, bool skip = false) -> double {
            double s = -1e18;
            double x_sqr = x * x;
            rep(i, 1, n) {
                const double cont = x_sqr * c[i][0] + x * c[i][1] + c[i][2];
                s = max(s, cont);
            }
            return s;
        };

        // cout << calc(0.5) << '\n';

        constexpr double eps = 1e-10;

        double lt = 0.0, rt = 1000.0;
        while (rt - lt > eps) {
            const double lft = lt + (rt - lt) / 3, rig = lt + (rt - lt) / 3 * 2;
            const double v_lft = calc(lft, true), v_rig = calc(rig, true);
            if (v_lft > v_rig)
                lt = lft;
            else
                rt = rig;
        }

        // if (calc(0, false) < calc(lt) + eps)
        //     lt = 0;
        // if (calc(1000, false) < calc(lt) + eps)
        //     lt = 1000;

        cout << fixed << setprecision(4) << calc(lt) << '\n';
    }

    return 0;
}