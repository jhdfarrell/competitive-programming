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
        int n, q;
        cin >> n >> q;
        struct Reg {
            int l, r;
        };
        vector<Reg> regs(q + 1);
        rep(i, 1, q) cin >> regs[i].l >> regs[i].r;

        auto ask = [](int l, int r) {
            int rtn;
            cout << "? " << l << ' ' << r << endl;
            cin >> rtn;
            return rtn;
        };
        auto answer = [](int x) {
            cout << "! " << x << endl;
            return;
        };

        int l, r;
        int ans = 0;
        if (ask(1, n / 2) == 0) {
            l = n / 2 + 1, r = n;
            sort(regs.begin() + 1, regs.begin() + q + 1, [](auto& a, auto& b) { return a.r < b.r; });
            for (int i = 1; i <= q; ) {
                int j = i;
                while (j <= q && regs[j].r == regs[i].r)
                    ++j;
                --j;

                int mn = regs[i].l;
                rep(k, i, j)
                    mn = min(mn, regs[k].l);
                if (regs[i].r >= l && regs[i].r <= r) {
                    ans = max(ans, ask(mn, regs[i].r));
                }

                i = j + 1;
            }
        } else {
            l = 1, r = n / 2;
            sort(regs.begin() + 1, regs.begin() + q + 1, [](auto& a, auto& b) { return a.l < b.l; });
            for (int i = 1; i <= q; ) {
                int j = i;
                while (j <= q && regs[j].l == regs[i].l)
                    ++j;
                --j;

                int mx = regs[i].r;
                rep(k, i, j)
                    mx = max(mx, regs[k].r);
                if (regs[i].l >= l && regs[i].l <= r) {
                    ans = max(ans, ask(regs[i].l, mx));
                }

                i = j + 1;
            }
        }
        answer(ans);
    }

    return 0;
}