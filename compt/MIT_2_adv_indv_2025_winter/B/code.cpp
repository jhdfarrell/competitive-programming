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

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        struct Point {
            int x, y;
            constexpr bool operator<(const Point& oth) const {
                return y < oth.y;
            }
        };
        vector<Point> pts(n + 1);
        rep(i, 1, n) {
            int x, y;
            cin >> x >> y;
            x <<= 1, y <<= 1;
            pts[i] = Point({ x, y });
        }

        sort(pts.begin() + 1, pts.begin() + n + 1);

        auto check = [&](int r) -> bool {
            struct Square {
                int low_x, hig_x;
                int low_y, hig_y;
                constexpr bool operator<(const Square& oth) const {
                    return low_y < oth.low_y;
                }
            };

            vector<Square> sqrs(n + 1);
            rep(i, 1, n) {
                int x = pts[i].x, y = pts[i].y;
                sqrs[i] = Square({ x - r, x + r, y - r, y + r });
            }

            // sort(sqrs.begin() + 1, sqrs.begin() + n + 1);
            ll mn_hig_x = inf_ll;
            for (int i = n, j = n; i >= 1; --i) {
                while (j >= 1 && sqrs[j].low_y > sqrs[i].hig_y) {
                    mn_hig_x = min(mn_hig_x, sqrs[j].hig_x);
                    --j;
                }

                if (mn_hig_x < sqrs[i].low_x)
                    return false;
            }

            return true;
        };

        int lt = 0, rt = 2000000000;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            if (check(mid)) {
                rt = mid - 1;
            } else {
                lt = mid + 1;
            }
        }

        const int ans = rt + 1;
        cout << ans << '\n';
    }

    return 0;
}