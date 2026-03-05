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
        int n, k;
        cin >> n >> k;
        vector<int> a(n + 1, 0);
        rep(i, 1, n) cin >> a[i];

        auto check = [&](const int lim) -> bool {
            unordered_map<int, int> occ, sp;
            rep(i, 1, n) occ[a[i]] += 1;
            rep(i, 1, n * 2 + 10) sp[i] = sp[i - 1] + max(1, occ[i]);

            struct Reg {
                int l, r;
                int base, extra;
                inline Reg(int l, int r) : l(l), r(r), base(0), extra(0) {}
            };

            vector<int> minus(n * 2, 0);
            rep(i, 1, n * 2) minus[i - 1] = i;

            while (true) {
                vector<Reg> regs;
                rep(l, 1, n * 2) {
                    if (!occ[l]) continue;
                    int r = l;
                    while (r + 1 <= n * 2 && occ[r + 1])
                        ++r;
                    regs.emplace_back(l, r);
                    l = r;
                }

                const int m = regs.size();

                vector<int> new_minus;

                for (int pos : minus) {
                    if (occ[pos + 1])
                        continue;
                }

                minus = new_minus;
            }
        };

        int lt = 0, rt = n * 100;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            if (check(mid)) rt = mid - 1;
            else lt = mid + 1;
        }

        cout << rt + 1 << '\n';
    }

    return 0;
}