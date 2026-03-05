// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <functional>
#include <algorithm>
// #include <iomanip>
// #include <cstdlib>
#include <list>
// #include <ctime>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <cassert>
using namespace std;
typedef long long ll;
#define int ll
typedef unsigned long long ull;
typedef long double ld;
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

constexpr int mod = 998244353, inf = 0x3f3f3f3f;

int binarySearch(int lt, int rt, function<bool(int)> && check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

inline int fstPow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1) rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}

inline int rev(const int x) {
    return fstPow(x, mod - 2);
}

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<int> a(n + 1, 0), b(n + 1, 0);
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, n) cin >> b[i];
        ll ans = 1LL;
        vector<int> ca = a, cb = b;
        sort(ca.begin() + 1, ca.end()), sort(cb.begin() + 1, cb.end());
        rep(i, 1, n) ans = ans * min(ca[i], cb[i]) % mod;
        cout << ans << ' ';
        
        while (q--) {
            int opt, x; cin >> opt >> x;
            if (opt == 1) {
                const int ind = --upper_bound(ca.begin() + 1, ca.end(), a[x]) - ca.begin();
                // if (ind > n) {
                //     cout << "";
                // }
                ans = ans * rev(min(ca[ind], cb[ind])) % mod * min(ca[ind] + 1, cb[ind]) % mod;
                ++ca[ind];
                ++a[x];
            } else {
                const int ind = --upper_bound(cb.begin() + 1, cb.end(), b[x]) - cb.begin();
                // if (ind > n) {
                //     cout << "";
                // }
                ans = ans * rev(min(ca[ind], cb[ind])) % mod * min(ca[ind], cb[ind] + 1) % mod;
                ++cb[ind];
                ++b[x];
            }
            // cerr << "\nans: ";
            cout << ans << ' ';
        }
        cout << '\n';
    }

    return 0;
}
