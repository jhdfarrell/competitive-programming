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
        int n, m;
        cin >> n >> m;
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];

        vector<int> pres(n + 1, 0);
        rep(i, 1, n) {
            pres[i] = pres[i - 1] + (a[i] == 1);
        }

        vector<int> cont(n + 1, 0);
        rep(i, 2, n) {
            cont[i] = cont[i - 1] + (a[i - 1] == a[i]);
        }

        rep(i, 1, m) {
            int l, r;
            cin >> l >> r;
            if ((r - l + 1) % 3 || (pres[r] - pres[l - 1]) % 3)
                cout << "-1\n";
            else {
                if (cont[r] - cont[l] > 0)
                    cout << (r - l + 1) / 3 << '\n';
                else
                    cout << (r - l + 1) / 3 + 1 << '\n';
            }
        }
    }

    return 0;
}