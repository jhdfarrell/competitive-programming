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

constexpr int max_nodes = 25000000;

int n;

struct SegTree {
    struct Node {
        int cnt_black, lc, rc;
        Node() : cnt_black(0), lc(0), rc(0) {}
    } nodes[max_nodes];
    int cnt_node = 0;

    SegTree() {
        nodes[cnt_node = 1] = Node();
    }

    int query(int x, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) {
            return nodes[x].cnt_black;
        } else {
            const int mid = l + r >> 1;

            if (!nodes[x].lc) {
                nodes[x].lc = ++cnt_node;
                nodes[cnt_node] = Node();
            }
            if (!nodes[x].rc) {
                nodes[x].rc = ++cnt_node;
                nodes[cnt_node] = Node();
            }

            if (nodes[x].cnt_black == r - l + 1)
                nodes[nodes[x].lc].cnt_black = mid - l + 1,
                nodes[nodes[x].rc].cnt_black = r - (mid + 1) + 1;

            int rtn = 0;

            if (mid >= ql) {
                rtn += query(nodes[x].lc, l, mid, ql, qr);
            }
            if (mid + 1 <= qr) {
                rtn += query(nodes[x].rc, mid + 1, r, ql, qr);
            }
            return rtn;
        }
    }

    void paint(int x, int l, int r, int ql, int qr) {
        if (l >= ql && r <= qr) {
            nodes[x].cnt_black = r - l + 1;
        } else {
            const int mid = l + r >> 1;

            if (!nodes[x].lc) {
                nodes[x].lc = ++cnt_node;
                nodes[cnt_node] = Node();
            }
            if (!nodes[x].rc) {
                nodes[x].rc = ++cnt_node;
                nodes[cnt_node] = Node();
            }

            if (nodes[x].cnt_black == r - l + 1)
                nodes[nodes[x].lc].cnt_black = mid - l + 1,
                nodes[nodes[x].rc].cnt_black = r - (mid + 1) + 1;

            if (mid >= ql) {
                paint(nodes[x].lc, l, mid, ql, qr);
            }
            if (mid + 1 <= qr) {
                paint(nodes[x].rc, mid + 1, r, ql, qr);
            }

            nodes[x].cnt_black = nodes[nodes[x].lc].cnt_black + nodes[nodes[x].rc].cnt_black;
        }
    }
} tree;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int q;
    cin >> n >> q;

    int ans = 0;
    rep(idq, 1, q) {
        int l, r;
        cin >> l >> r;
        ans += (r - l + 1) - tree.query(1, 1, n, l, r);
        tree.paint(1, 1, n, l, r);
        cout << n - ans << '\n';
        // cerr << " : ";
        // rep(i, 1, n)
        //     cerr << tree.query(1, 1, n, i, i);
        // cerr << "\n";
    }

    return 0;
}