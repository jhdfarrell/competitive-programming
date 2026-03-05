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
// #define int ll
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
        vector<int> p(n + 2, 0);
        rep(i, 1, n) cin >> p[i];
        string str; cin >> str;
        vector<int> x(n + 2, 0);
        rep(i, 1, n) x[i] = str[i - 1] - '0';

        vector<int> suf_mx(n + 2, 0), suf_mx_id(n + 2, 0), suf_mn(n + 2, n + 1), suf_mn_id(n + 2, 0);
        per(i, n, 1) {
            if (p[i] > suf_mx[i + 1])
                suf_mx[i] = p[i],
                suf_mx_id[i] = i;
            else
                suf_mx[i] = suf_mx[i + 1],
                suf_mx_id[i] = suf_mx_id[i + 1];

            if (p[i] < suf_mn[i + 1])
                suf_mn[i] = p[i],
                suf_mn_id[i] = i;
            else
                suf_mn[i] = suf_mn[i + 1],
                suf_mn_id[i] = suf_mn_id[i + 1];
        }

        int k = 0;
        vector<pair<int, int>> opers(1, mp(0, 0));

        for (k = 1; k <= 7; ++k) {
            bool check = true;
            rep(i, 1, n) check &= (!x[i]);
            if (check) {
                --k;
                break;
            }
            if (k > 5)
                break;

            int l = 1;
            while (l <= n && !x[l])
                ++l;
            assert(l <= n);
            if (l == 1 || l == n) {
                k = 6;
                break;
            }

            int r = n;
            while (r >= 1 && !x[r])
                --r;
            assert(r >= 1);

            int mn_left = n + 1, mx_left = 0;
            int mn_left_id = n + 1, mx_left_id = 0;
            rep(i, 1, l - 1) {
                if (p[i] > mx_left) {
                    mx_left = p[i];
                    mx_left_id = i;
                }
                if (p[i] < mn_left) {
                    mn_left = p[i];
                    mn_left_id = i;
                }
            }

            int mn_right = n + 1, mx_right = 0;
            int mn_right_id = n + 1, mx_right_id = 0;
            rep(i, r + 1, n) {
                if (p[i] > mx_right) {
                    mx_right = p[i];
                    mx_right_id = i;
                }
                if (p[i] < mn_right) {
                    mn_right = p[i],
                        mn_right_id = i;
                }
            }

            int mn = min(p[mn_left_id], p[mx_right_id]), mx = max(p[mn_left_id], p[mx_right_id]);
            opers.eb(mp(mn_left_id, mx_right_id));

            for (int i = l; i <= r; ++i) {
                if (p[i] >= mn && p[i] <= mx)
                    x[i] = 0;
            }
        }

        if (k > 5) {
            cout << "-1\n";
            continue;
        } else {
            cout << k << '\n';
            rep(i, 1, k)
                cout << opers[i].fi << ' ' << opers[i].se << '\n';
        }
    }

    return 0;
}