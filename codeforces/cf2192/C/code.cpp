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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, h, k;
        cin >> n >> h >> k;
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];

        vector<ll> pres(n + 1, 0LL);

        for (int i = 1; i <= n; ++i)
            pres[i] = pres[i - 1] + a[i];

        ll ans = 0LL;

        if (h % pres[n] == 0) {
            const ll ans = (ll)(n + k) * (h / pres[n] - 1) + n;
            cout << ans << '\n';
            continue;
        }

        const int fix_rounds = h / pres[n];
        ans += fix_rounds * (ll)(n + k);

        h -= h / pres[n] * pres[n];
        assert(h != 0);

        int fst;
        for (fst = 1; fst <= n; ++fst) {
            if (pres[fst] >= h)
                break;
        }
        assert(fst <= n);
        if (fst == 1) {
            cout << ans + 1 << '\n';
            continue;
        }

        int mx = 0;
        for (int i = fst; i <= n; ++i)
            mx = max(mx, a[i]);

        int min_cont = fst;

        for (int j = 1; j < fst; ++j) {
            int lt = j, rt = n;
            while (lt <= rt) {
                const int mid = lt + rt >> 1;
                const ll ck = pres[mid] - a[j] + mx;
                if (ck >= h)
                    rt = mid - 1;
                else
                    lt = mid + 1;
            }
            const int new_fst = rt + 1;
            min_cont = min(min_cont, new_fst);
        }

        ans += min_cont;
        cout << ans << '\n';
    }

    return 0;
}