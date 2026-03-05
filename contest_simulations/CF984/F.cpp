#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
#define int ll

ll lg2(ll x) {
    int rtn = -1;
    for (; x; x >>= 1)
        ++rtn;
    return rtn;
}
ll xorPres(const ll x) {
    if (!x) return 0;
    if (x == 1) return 1;
    if (x + 1 == (1LL << lg2(x + 1))) return 0;
    // cout << x << '\n';
    const ll lg = lg2(x);
    if (x - (1LL << lg) & 1) return (lg == 1 ? 1 : 0) ^ xorPres(x ^ 1LL << lg);
    return (lg == 1 ? 1 : 0) ^ xorPres(x ^ 1LL << lg) ^ 1LL << lg;
}

ll xorDel(const ll x, const ll modPow, const ll rem) {
    if (!x) return 0;
    const ll base = xorPres(x);
    if (x < rem) return base;
    const ll deli = (x % (1LL << modPow) >= rem ? x >> modPow : (x >> modPow) - 1);
    if (deli & 1) return base ^ xorPres(deli) << modPow;
    return base ^ xorPres(deli) << modPow ^ rem;
}

ll xorRange(const ll l, const ll r, const ll modPow, const ll rem) {
    const ll rm = xorDel(r, modPow, rem), lm = xorDel(l - 1LL, modPow, rem);
    return rm ^ lm;
}

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    int T; cin >> T;
    while (T--) {
        ll l, r, i, k;
        cin >> l >> r >> i >> k;
        // int sum = 0;
        // for (int x = l; x <= r; ++x)
        //     if (x % (1 << i) != k)
        //         sum ^= x;
        // cout << sum << '\n';
        cout << xorRange(l, r, i, k) << '\n';
    }
    return 0;
}