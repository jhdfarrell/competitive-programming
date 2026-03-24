#pragma GCC optimize("O2")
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
        int m, q;
        cin >> m >> q;
        string str;
        cin >> str;
        str = " " + str;

        while (q--) {
            int L, R;
            cin >> L >> R;
            string s = str.substr(L - 1, R - L + 2);
            s[0] = ' ';
            const int n = s.length() - 1;

            vector<int> nxt(n + 1, 0);
            for (int i = 2; i <= n; ++i) {
                nxt[i] = nxt[i - 1];
                while (nxt[i] && s[nxt[i] + 1] != s[i])
                    nxt[i] = nxt[nxt[i]];
                if (s[nxt[i] + 1] == s[i])
                    ++nxt[i];
            }

            vector<int> f(n + 1, 0);
            for (int i = 0; i <= n; ++i)
                f[i] = (nxt[nxt[i]] == 0 ? nxt[i] : f[nxt[i]]);

            ll ans = 0LL;

            vector<int> g(n + 1, 0);
            g[0] = 0;
            for (int i = 1; i <= n; ++i) {
                if (nxt[i] != 0)
                    g[i] = g[i - f[i]] + 1;
                else
                    g[i] = 1;
                ans += g[i];
            }

            cout << ans << '\n';
        }
    }

    return 0;
}
