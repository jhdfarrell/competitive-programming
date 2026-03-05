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
#define int ll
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
// ll supermod(ll x) {
//     return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
// }

int popcount(ll x) {
    int rtn = 0;
    for (; x; x -= (x & -x))
        ++rtn;
    return rtn;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        ll n, m;
        cin >> n >> m;

        vector<pair<int, int>> blocks;
        constexpr int mlg = 30;

        for (int k = mlg - 1; k >= 0; --k) {
            if (!(n >> k & 1))
                continue;

            int p = k;
            while (p >= 0 && (n >> p & 1))
                --p;
            ++p;

            blocks.emplace_back(k, p);

            k = p;
        }

        ll ans = 0LL;
        for (int st = 0; st < (1 << blocks.size()); ++st) {
            int lft = m;
            lft -= popcount(st);
            if (lft < 0)
                continue;
            int cur = n;

            ll cont = 0LL;
            // for (int j = 0; j < blocks.size(); ++j)
            for (int j = blocks.size() - 1; j >= 0; --j)
                if (st >> j & 1) {
                    const int k = blocks[j].fi;
                    int p = k;
                    while (p >= 0 && (cur >> p & 1))
                        --p;
                    ++p;

                    const int a = popcount(cur);
                    cur += (1LL << p);
                    const int b = popcount(cur);
                    const int diff = a - b + 1;
                    cont += diff;
                }

            while (lft > 0) {
                while (!(cur & 1))
                    cur >>= 1;
                if (cur == 1) {
                    cont += lft;
                    break;
                }
                const int a = popcount(cur);
                cur += (cur & -cur);
                const int b = popcount(cur);
                const int diff = a - b + 1;
                cont += diff;

                lft -= 1;
            }

            ans = max(ans, cont);
        }

        cout << ans << '\n';
    }

    return 0;
}