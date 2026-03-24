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
        int n, q;
        cin >> n >> q;
        string s;
        cin >> s;
        s = " " + s;

        vector<int> nxt(n + 1, 0), f(n + 1, 0), g(n + 1, 0);

        while (q--) {
            int L, R;
            cin >> L >> R;

            nxt[1] = 0;
            f[1] = 0;
            for (int i = L + 1; i <= R; ++i) {
                nxt[i - L + 1] = nxt[i - L];
                while (nxt[i - L + 1] && s[L + nxt[i - L + 1]] != s[i])
                    nxt[i - L + 1] = nxt[nxt[i - L + 1]];
                if (s[L + nxt[i - L + 1]] == s[i])
                    ++nxt[i - L + 1];

                f[i - L + 1] = f[i - L];
                while (f[i - L + 1] && (s[L + f[i - L + 1]] != s[i] || (f[i - L + 1] + 1) * 2 > i - L + 1))
                    f[i - L + 1] = f[f[i - L + 1]];
                if (s[L + f[i - L + 1]] == s[i])
                    ++f[i - L + 1];
            }

            ll ans = 0LL;

            g[L - 1] = 0;
            for (int i = L, j = 0; i <= R; ++i) {
                while (j && s[L + j] != s[i])
                    j = nxt[j];
                if (s[L + j] == s[i])
                    ++j;

                g[i] = 1;
                for (int x = f[j]; x; x = f[x]) {
                    g[i] = max(g[i], g[i - x] + 1);
                }
                ans += g[i];
            }

            cout << ans << '\n';
        }
    }

    return 0;
}
