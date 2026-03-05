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
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

inline int mabs(int x) { return x < 0 ? -x : x; }
constexpr int mlg = 32;

int out(int x) {
    if (!x) {
        cout << 0;
    } else {
        out(x >> 1);
        cout << (x & 1);
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    // int x;
    // cin >> x;
    // out(x);

    int T; cin >> T;
    while (T--) {
        int a, b;
        cin >> a >> b;

        int ans = inf_ll, best_p = 0, best_q = 0;
        auto update = [&ans, &best_p, &best_q, a, b](int new_p, int new_q) {
            const int new_ans = mabs(new_p - a) + mabs(new_q - b);
            if (new_ans < ans)
                best_p = new_p, best_q = new_q, ans = new_ans;
        };

        for (int p_geq = 0; p_geq <= 1; ++p_geq) {
            for (int i = -1; i < mlg; ++i) {
                int p = a;
                if (i >= 0) {
                    if (p_geq && !(a >> i & 1))
                        p = ((a >> i) | 1) << i;
                    else if (p_geq)
                        continue;

                    if (!p_geq && (a >> i & 1))
                        p = ((a >> i + 1)) << i + 1;
                    else if (!p_geq)
                        continue;
                }

                for (int q_geq = 0; q_geq <= 1; ++q_geq) {
                    for (int j = -1; j < mlg; ++j) {
                        int q = b;
                        if (j >= 0) {
                            if (q_geq && !(b >> j & 1))
                                q = ((b >> j) | 1) << j;
                            else if (q_geq)
                                continue;

                            if (!q_geq && (b >> j & 1))
                                q = ((b >> j + 1)) << j + 1;
                            else if (!q_geq)
                                continue;
                        }

                        if (p & q)
                            continue;

                        int tmp_p = p;

                        for (int k = max(i, j) - 1; k >= 0; --k) {
                            if (k < i && !p_geq && !(q >> k & 1))
                                p |= 1LL << k;
                            else if (k < j && !q_geq && !(p >> k & 1))
                                q |= 1LL << k;
                        }
                        assert(!(p & q));
                        update(p, q);

                        p = tmp_p;
                    }
                }
            }
        }

        cout << best_p << ' ' << best_q << '\n';
        // cerr << "dist: " << ans << '\n';
    }

    return 0;
}


