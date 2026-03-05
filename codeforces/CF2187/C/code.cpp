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

// constexpr int inf_int = 0x3f3f3f3f;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];

        bool sorted = true;
        rep(i, 1, n - 1)
            if (a[i] > a[i + 1])
                sorted = false;
        if (sorted) {
            cout << "-1\n";
            continue;
        }

        int mn = inf_int, mx = -inf_int;
        rep(i, 1, n) {
            mn = min(mn, a[i]);
            mx = max(mx, a[i]);
        }

        vector<int> b = a;
        sort(b.begin() + 1, b.begin() + n + 1);

        auto check = [&n, &a, &b, &mn, &mx](const int k) -> bool {
            rep(i, 1, n) {
                if (a[i] > mx - k && a[i] < mn + k && a[i] != b[i])
                    return false;
            }

            return true;
        };

        int lt = 1, rt = inf_int;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            if (check(mid))
                lt = mid + 1;
            else
                rt = mid - 1;
        }

        cout << lt - 1 << '\n';
    }

    return 0;
}