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

constexpr int maxn = 10000010;

int n, p[maxn];

struct Treap {
    struct Node {
        int val, rd;
        int fa, lc, rc;
    } nodes[maxn];
    int cnt_node = 0;

    int biggest_node;

    Treap() {
        nodes[0].fa = 0;
        nodes[0].lc = nodes[0].rc = 0;
        nodes[0].val = 0;
        nodes[0].rd = -inf_int;
        biggest_node = 0;
    }

    void pushup(int x) {
        while (true) {
            const int fa = nodes[x].fa;
            if (!x || nodes[x].rd >= nodes[fa].rd)
                return;

            const int x_lc = nodes[x].lc, x_rc = nodes[x].rc;
            const int fa_fa = nodes[fa].fa, fa_lc = nodes[fa].lc, fa_rc = nodes[fa].rc;

            if (x == fa_lc) {
                nodes[x].fa = fa_fa;
                nodes[x].rc = fa;
                nodes[fa].lc = x_rc;
                nodes[fa].fa = x;
                nodes[x_rc].fa = fa;
            } else {
                nodes[x].fa = fa_fa;
                nodes[x].lc = fa;
                nodes[fa].rc = x_lc;
                nodes[fa].fa = x;
                nodes[x_lc].fa = fa;
            }

            if (fa != 0) {
                if (nodes[fa_fa].lc == fa)
                    nodes[fa_fa].lc = x;
                else
                    nodes[fa_fa].rc = x;
            }
        }
    }

    void insert(int val, int rd) {
        // int x = 0;
        // while (true) {
        //     if (val > nodes[x].val) {
        //         if (nodes[x].rc == 0) {
        //             ++cnt_node;
        //             nodes[cnt_node] = Node({ val, rd, x, 0, 0 });
        //             nodes[x].rc = cnt_node;
        //             pushup(cnt_node);
        //             break;
        //         }
        //         x = nodes[x].rc;
        //     } else {
        //         if (nodes[x].lc == 0) {
        //             ++cnt_node;
        //             nodes[cnt_node] = Node({ val, rd, x, 0, 0 });
        //             nodes[x].lc = cnt_node;
        //             pushup(cnt_node);
        //             break;
        //         }
        //         x = nodes[x].lc;
        //     }
        // }

        ++cnt_node;
        nodes[cnt_node] = Node({ val, rd, biggest_node, 0, 0 });
        nodes[biggest_node].rc = cnt_node;
        pushup(cnt_node);
        biggest_node = cnt_node;
    }

    void log() {
        ll fl = 0LL, fr = 0LL;
        rep(i, 1, cnt_node) {
            fl ^= (ll)nodes[i].val * (nodes[nodes[i].lc].val + 1);
            fr ^= (ll)nodes[i].val * (nodes[nodes[i].rc].val + 1);
        }
        cout << fl << ' ' << fr << '\n';
    }
} tr;

void read(int& rtn) {
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9') {
        rtn = (rtn << 3) + (rtn << 1) + c - '0';
        c = getchar();
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    // cin >> n;
    // rep(i, 1, n) cin >> p[i];
    read(n);
    rep(i, 1, n) read(p[i]);

    rep(i, 1, n) {
        tr.insert(i, p[i]);
    }

    tr.log();

    return 0;
}