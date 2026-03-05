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

constexpr int maxn = 500010;

int n;
string str;
int pres_a[maxn], pres_b[maxn];
int f[maxn], g[maxn];

inline void mrange(int& rtn) {
    if (rtn >= mod)
        rtn -= mod;
    if (rtn <= -mod)
        rtn += mod;
}

inline void madd(int& rtn, int delt) {
    rtn += delt;
    if (rtn >= mod)
        rtn -= mod;
    if (rtn <= -mod)
        rtn += mod;
}

vector<int> unload_at[maxn];

#define tx nodes[x]
#define lc nodes[x<<1]
#define rc nodes[x<<1|1]
struct SegTree {
    struct Node {
        int l, r, sum;
    } nodes[maxn << 2];

    inline void pushup(int x) {
        tx.sum = lc.sum + rc.sum;
        mrange(tx.sum);
    }

    void construct(int x, int l, int r) {
        tx.l = l, tx.r = r, tx.sum = 0;
        if (l == r) {
            // 
        } else {
            const int mid = l + r >> 1;
            construct(x << 1, l, mid);
            construct(x << 1 | 1, mid + 1, r);
            pushup(x);
        }
    }

    void add(int x, int pos, int delt) {
        if (tx.l == tx.r) {
            madd(tx.sum, delt);
        } else {
            if (lc.r >= pos)
                add(x << 1, pos, delt);
            else
                add(x << 1 | 1, pos, delt);
            pushup(x);
        }
    }

    int ask(int x, int ql, int qr) {
        if (tx.l >= ql && tx.r <= qr) {
            return tx.sum;
        } else {
            int rtn = 0;
            if (lc.r >= ql)
                madd(rtn, ask(x << 1, ql, qr));
            if (rc.l <= qr)
                madd(rtn, ask(x << 1 | 1, ql, qr));
            return rtn;
        }
    }
} tree_odd, tree_even;

int pres_f[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n;
    cin >> str;
    str = " " + str;
    rep(i, 1, n)
        pres_a[i] = pres_a[i - 1] + (str[i] == 'R');
    rep(i, 1, n)
        pres_b[i] = pres_b[i - 1] + (str[i] == 'B');

    tree_odd.construct(1, 0, n);
    tree_even.construct(1, 0, n);

    int lt, rt;
    f[0] = 1, g[0] = 1;
    pres_f[0] = 1;
    tree_even.add(1, 0, 1);

    lt = 1, rt = n;
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (pres_b[mid] > 0)
            rt = mid - 1;
        else
            lt = mid + 1;
    }
    const int k = rt + 1;
    if (k * 2 <= n)
        unload_at[k * 2].push_back(0);

    rep(i, 1, n) {
        for (int x : unload_at[i]) {
            if (x & 1) {
                tree_odd.add(1, x, -g[x]);
            } else {
                tree_even.add(1, x, -g[x]);
            }
        }

        lt = 1, rt = i / 2;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            const int sum_a = pres_a[i] - pres_a[i - mid];
            if (sum_a == 0)
                lt = mid + 1;
            else
                rt = mid - 1;
        }
        const int max_j = lt - 1;
        if (max_j > 0) {
            f[i] = ((i & 1) ? tree_odd.ask(1, i - max_j * 2, i - 2) : tree_even.ask(1, i - max_j * 2, i - 2));
        } else {
            f[i] = 0;
        }
        pres_f[i] = pres_f[i - 1];
        madd(pres_f[i], f[i]);

        lt = 1, rt = i;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            const int sum_a = pres_a[i] - pres_a[i - mid];
            const int sum_b = pres_b[i] - pres_b[i - mid];
            if (sum_a == 0 && sum_b == 0)
                lt = mid + 1;
            else
                rt = mid - 1;
        }
        const int max_empties = lt - 1;
        g[i] = f[i];
        madd(g[i], pres_f[i - 1]);
        madd(g[i], -pres_f[i - max_empties - 1]);

        if (i & 1)
            tree_odd.add(1, i, g[i]);
        else
            tree_even.add(1, i, g[i]);

        // cerr << i << ' ' << f[i] << ',' << g[i] << '\n';

        lt = 1, rt = n - i;
        while (lt <= rt) {
            const int mid = lt + rt >> 1;
            if (pres_b[i + mid] - pres_b[i] > 0)
                rt = mid - 1;
            else
                lt = mid + 1;
        }
        const int k = rt + 1;
        if (i + k * 2 <= n)
            unload_at[i + k * 2].push_back(i);
    }
    // cerr << '\n';

    cout << (g[n] % mod + mod) % mod << '\n';

    return 0;
}


