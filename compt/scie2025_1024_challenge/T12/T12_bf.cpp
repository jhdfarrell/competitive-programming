/*
i love nfls!!!!!!!
-by huidong jin 25824
*/
// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;

// #define ONLINE_JUDGE

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline int mmod(const ll x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

int floor_log(int x) {
    int cnt = 0;
    while (x)
        x >>= 1,
        ++cnt;
    assert(cnt);
    return cnt - 1;
}

bool aligned_smaller(int a, int b) {
    int lg_a = floor_log(a), lg_b = floor_log(b);
    if (lg_a < lg_b)
        a <<= (lg_b - lg_a);
    else
        b <<= (lg_a - lg_b);
    return a < b;
}

constexpr int maxn = 100010, maxq = 100010;
// constexpr int maxn = 21, maxq = 21;

int n, q;
int a[maxn], lg[maxn], aligned[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> q;
    assert(n <= 100000 && q <= 100000);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        assert(1 <= a[i] && a[i] <= 1000000000);
    }

    for (int i = 1; i <= n; ++i) {
        const int floor_log_ai = floor_log(a[i]);
        lg[i] = floor_log_ai;
        aligned[i] = (a[i] << (30 - floor_log_ai));
    }

    for (int i = 1; i <= q; ++i) {
        int tp;
        cin >> tp;
        if (tp == 1) {
            int x;
            cin >> x;
            ++lg[x];
        } else {
            int l, r;
            cin >> l >> r;

            int ans = 0;
            for (int i = l + 1, mx_lg = lg[l], mx_align = aligned[l]; i <= r; ++i) {
                if (mx_align <= aligned[i]) {
                    if (mx_lg <= lg[i]) {
                        const int cont = 0;
                        ans += cont;
                        mx_lg = lg[i];
                        mx_align = aligned[i];
                    } else if (mx_lg > lg[i]) {
                        const int cont = mx_lg - lg[i];
                        ans += cont;
                        mx_align = aligned[i];
                    }
                } else if (mx_align > aligned[i]) {
                    if (mx_lg < lg[i]) {
                        const int cont = 0;
                        ans += cont;
                        mx_lg = lg[i];
                        mx_align = aligned[i];
                    } else if (mx_lg >= lg[i]) {
                        const int cont = mx_lg - lg[i] + 1;
                        ans += cont;
                        mx_lg = mx_lg + 1;
                        mx_align = aligned[i];
                    }
                }
            }
            cout << ans << '\n';
        }
    }

    return 0;
}

// 10 3
// 5 2 7 3 2 9 6 3 3 5
// 2 1 10
// 1 1
// 2 1 10

