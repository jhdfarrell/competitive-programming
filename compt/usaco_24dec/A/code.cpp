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

constexpr int maxn = 100010;

int n;
int a[maxn];
int B;

vector<int> by_label[maxn];

int ans[maxn];
int diff[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    rep(i, 1, n)
        cin >> a[i];

    int B = 1;
    while ((B + 1) * (B + 1) <= n)
        ++B;

    rep(i, 1, n) {
        by_label[a[i]].push_back(i);
    }

    rep(label, 1, n) {
        const int m = by_label[label].size();

        auto check = [&](const int x) {
            int lst = -inf_int, rtn = 0;
            for (int pos : by_label[label]) {
                if (pos > lst + x) {
                    rtn += 1;
                    lst = pos;
                }
            }
            return rtn;
        };

        if (m <= B) {
            int lst = n + 1;
            rep(cnt, 1, m) {
                int lt = 1, rt = n;
                while (lt <= rt) {
                    const int mid = lt + rt >> 1;
                    const int ck = check(mid);
                    if (ck <= cnt) {
                        rt = mid - 1;
                    } else {
                        lt = mid + 1;
                    }
                }
                const int fst = rt + 1;

                if (check(fst) != cnt)
                    continue;
                diff[fst] += cnt, diff[lst] -= cnt;
                lst = fst;
            }
        } else {
            rep(x, 1, n) {
                int cnt = 0;
                int pos = 1;
                while (pos <= n) {
                    const int fst_geq = lower_bound(by_label[label].begin(), by_label[label].end(), pos) - by_label[label].begin();
                    if (fst_geq >= by_label[label].size())
                        break;
                    cnt += 1;
                    pos = by_label[label][fst_geq] + x + 1;
                }
                ans[x] += cnt;
            }
        }
    }

    rep(i, 1, n)
        diff[i] += diff[i - 1],
        ans[i] += diff[i];
    rep(i, 1, n)
        cout << ans[i] << '\n';

    return 0;
}