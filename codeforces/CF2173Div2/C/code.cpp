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

constexpr int max_pr = 100000;
int cnt_pr = 0;
bool isnot[max_pr];
int prs[max_pr];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    for (int i = 2; i < max_pr; ++i) {
        if (!isnot[i]) {
            prs[++cnt_pr] = i;
        }
        for (int j = 1; j <= cnt_pr; ++j) {
            const ll x = prs[j] * (ll)i;
            if (x >= max_pr)
                break;
            isnot[x] = true;
            if (!(i % prs[j]))
                break;
        }
    }

    int T; cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n + 1, 0);
        rep(i, 1, n) cin >> a[i];

        unordered_map<int, int> in_a;
        rep(i, 1, n) in_a[a[i]] += 1;

        bool invalid = false;

        sort(a.begin() + 1, a.begin() + n + 1);
        rep(i, 1, n) {
            const int x = a[i];
            if (k / x > n) {
                invalid = true;
                break;
            }

            for (int y = x; y <= k; y += x) {
                if (!in_a[y]) {
                    invalid = true;
                    break;
                }
            }
            if (invalid)
                break;
        }

        if (invalid) {
            cout << "-1\n";
            continue;
        } else if (a[1] == 1) {
            cout << "1\n1\n";
            continue;
        }

        int ans = 0;
        vector<int> b(n + 1, 0);
        unordered_map<int, bool> marked;
        rep(i, 1, n) {
            int x = a[i];

            // int found = 0;
            // for (int y = 1; y * y <= x; ++y) {
            //     if (x % y) continue;

            //     if (in_b[y])
            //         found = y;

            //     const int y_oth = x / y;
            //     if (in_b[y_oth])
            //         found = y_oth;

            //     if (found)
            //         break;
            // }

            // if (!found) {
            //     b[++ans] = a[i];
            //     in_b[a[i]] = true;
            // }

            if (!marked[a[i]]) {
                b[++ans] = a[i];

                for (int y = x; y <= k; y += x) {
                    marked[y] = true;
                }
            }
        }

        cout << ans << '\n';
        rep(i, 1, ans)
            cout << b[i] << ' ';
        cout << '\n';
    }

    return 0;
}