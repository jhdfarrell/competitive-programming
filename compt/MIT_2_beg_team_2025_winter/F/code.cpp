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
#define rep(k, l, r) for (int (i) = (l); (i) <= (r); ++(i))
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

    int test; cin >> test;
    while (test--) {
        int M, T, I;
        cin >> M >> I >> T;
        const int n = M + T + I;

        string ans;
        auto solve = [&ans](int a, int b, string char_a, string char_b) -> void {
            if (abs(a - b) > 1) {
                return;
            }

            if (a >= b) {
                rep(k, 1, b)
                    ans += char_a + char_b;
                if (a > b)
                    ans += char_a;
            } else if (b > a) {
                rep(k, 1, a)
                    ans += char_b + char_a;
                ans += char_b;
            }
        };

        if (M == 0 || T == 0 || I == 0) {
            if (M == 0)
                solve(T, I, "T", "I");
            else if (I == 0)
                solve(M, T, "M", "T");
            else if (T == 0)
                solve(M, I, "M", "I");
            else
                assert(false);
        } else if (M + T >= I && M + T - 2 * min(M, T) + 1 <= I + 1) {
            int x = 1;
            while (M + T - 2 * x + 1 > I + 1)
                ++x;

            const int C = M + T - 2 * x + 1;
            int cm = 0, ct = 0, ci = 0;
            if (C == I + 1) {
                assert(M - x + T - x == I);
                rep(k, 1, M - x)
                    ans += "MI", ++cm, ++ci;
                rep(k, 1, x)
                    ans += "MT", ++cm, ++ct;
                rep(k, 1, T - x)
                    ans += "IT", ++ci, ++ct;
            } else if (C == I) {
                assert(M - x + T - x + 1 == I);
                rep(k, 1, M - x)
                    ans += "MI", ++cm, ++ci;
                rep(k, 1, x)
                    ans += "MT", ++cm, ++ct;
                ans += "I", ++ci;
                rep(k, 1, T - x)
                    ans += "TI", ++ct, ++ci;
            } else if (C == I - 1) {
                assert(M - x + T - x + 2 == I);
                ans += "I", ++ci;
                rep(k, 1, M - x)
                    ans += "MI", ++cm, ++ci;
                rep(k, 1, x)
                    ans += "MT", ++cm, ++ct;
                ans += "I", ++ci;
                rep(k, 1, T - x)
                    ans += "TI", ++ct, ++ci;
            } else {
                assert(false);
            }
            assert(cm == M && ct == T && ci == I);
        } else if (M + T >= I && M + T - 2 * min(M, T) == I + 1) {
            int x;
            if (M <= T) {
                x = M;
                rep(k, 1, T - x - 1)
                    ans += "TI";
                rep(k, 1, x)
                    ans += "TM";
                ans += "T";
            } else {
                x = T;
                rep(k, 1, M - x - 1)
                    ans += "MI";
                rep(k, 1, x)
                    ans += "MT";
                ans += "M";
            }
        } else {
            // NO
        }

        if (ans.length() > 0) {
            cout << "YES\n";
            assert(ans.length() == M + I + T);
            rep(i, 1, n - 1)
                assert(ans[i] != ans[i + 1]);
            rep(i, 1, n - 2)
                assert(!(ans[i] == 'M' && ans[i + 1] == 'I' && ans[i + 2] == 'T' || ans[i] == 'T' && ans[i + 1] == 'I' && ans[i + 2] == 'M'));
            cout << ans << '\n';
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}