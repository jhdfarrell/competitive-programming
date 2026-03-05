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

constexpr int mod = 998244353;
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
// int supermod(int x) {
//     return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
// }
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

constexpr int maxn = 210;

int prod[maxn];

int ch(int n, int m) {
    if (m < 0 || m > n)
        return 0;
    return prod[n] * (ll)rev(prod[m]) % mod * rev(prod[n - m]) % mod;
}

#define fi first
#define se second

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    prod[0] = 1;
    rep(i, 1, maxn - 1)
        prod[i] = prod[i - 1] * i % mod;

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        n = s.length();
        s = " " + s;

        int ans = 0;
        for (int st = 1; st < (1LL << n); ++st) {
            string cur = " ";
            for (int i = 1; i <= n; ++i) {
                if (st >> (i - 1) & 1)
                    cur += s[i];
            }

            const int m = cur.length() - 1;

            if (m % 2)
                continue;

            int cnt = 0;
            bool invalid = false;
            rep(i, 1, m) {
                cnt += (cur[i] == '(') - (cur[i] == ')');
                if (cnt < 0) {
                    invalid = true;
                    break;
                }
            }
            invalid |= (cnt != 0);
            if (invalid)
                continue;

            vector<int> suf(m + 2, 0);
            per(i, m, 1)
                suf[i] = suf[i + 1] + (cur[i] == '(');

            bool flag = false;

            rep(i, 1, m - 1) {
                if (cur[i] == ')' && cur[i + 1] == '(' && suf[i + 2] > 0) {
                    flag = true;
                }
            }

            int score = (flag ? m - 2 : 0);
            if (score)
                ans += score;
        }

        ans = (ans % mod + mod) % mod;
        cout << ans << '\n';
    }

    return 0;
}