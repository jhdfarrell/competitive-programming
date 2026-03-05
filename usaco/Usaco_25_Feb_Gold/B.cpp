#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cassert>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <vector>
#include <functional>
using namespace std;
typedef long long ll;
// #define int ll

constexpr int maxn = 1000000010, maxm = 200010, maxq = 200010, mod = 1000000007;
constexpr int max_node = 17000000;

int mmod(int x) {
    return x >= mod ? x - mod < mod ? x - mod : x % mod : x < 0 ? x + mod >= 0 ? x + mod : x % mod : x;
}

ll mmod(ll x) {
    return x % mod;
}

constexpr int block_size = 40000;

int big_pow[block_size], sml_pow[block_size];

void preprocess() {
    int block_pow = 2;
    sml_pow[0] = big_pow[0] = 1;
    for (int i = 1; i < block_size; ++i) {
        sml_pow[i] = mmod(sml_pow[i - 1] << 1);
        block_pow = mmod(block_pow << 1);
    }
    for (int i = 1; i < block_size; ++i) {
        big_pow[i] = big_pow[i - 1] * (ll)block_pow % mod;
    }
}

int fstpow(int base, int exp) {
    // int rtn = 1;
    // while (exp) {
    //     if (exp & 1) {
    //         rtn = (ll)rtn * base % mod;
    //     }
    //     base = (ll)base * base % mod, exp >>= 1;
    // }
    // return rtn;
    return (ll)big_pow[exp / block_size] * sml_pow[exp % block_size] % mod;
}

int n, m, q;

struct SegTree {
    #define tx nodes[x]
    
    struct Node {
        int sum = 0, cnt = 0, lc, rc;
        bool lazy_flip;
    } nodes[max_node];
    int cnt_node = 0;

    void construct(int n) {
        nodes[++cnt_node] = { 0, 0, 0, 0, 0 };
    }

    int add_node(int l, int r) {
        nodes[++cnt_node] = { 0, 0, 0, 0, 0 };
        return cnt_node;
    }

    void negupdate(int x, int l, int r, int a, int b) {
        if (a && !b) tx.sum -= nodes[tx.lc].sum;
        if (!a && b) tx.sum -= nodes[tx.rc].sum;
    }
    
    void update(int x, int l, int r, int a, int b) {
        if (a && b) tx.sum = mmod(nodes[tx.lc].sum * (ll)fstpow(2, r - (l + r >> 1)) % mod + nodes[tx.rc].sum);
        else if (a && !b) tx.sum = mmod(nodes[tx.lc].sum * (ll)fstpow(2, r - (l + r >> 1)) % mod + tx.sum);
        else tx.sum = mmod(tx.sum + nodes[tx.rc].sum);
    }

    void pushdown(int x, int l, int r, int a, int b) {
        if (tx.lazy_flip) {
            if (!tx.lc && a) tx.lc = add_node(l, l + r >> 1);
            if (!tx.rc && b) tx.rc = add_node((l + r >> 1) + 1, r);

            int lc_l = l;
            int lc_r = l + r >> 1;
            int rc_l = lc_r + 1;
            int rc_r = r;

            if (tx.lc) {
                nodes[tx.lc].sum = mmod((fstpow(2, lc_r - lc_l + 1) - 1) - nodes[tx.lc].sum);
                nodes[tx.lc].cnt = (lc_r - lc_l + 1) - nodes[tx.lc].cnt;
                nodes[tx.lc].lazy_flip = !nodes[tx.lc].lazy_flip;
            }

            if (tx.rc) {
                nodes[tx.rc].sum = mmod((fstpow(2, rc_r - rc_l + 1) - 1) - nodes[tx.rc].sum);
                nodes[tx.rc].cnt = (rc_r - rc_l + 1) - nodes[tx.rc].cnt;
                nodes[tx.rc].lazy_flip = !nodes[tx.rc].lazy_flip;
            }
            
            tx.lazy_flip = false;
        }
    }

    void flip(int x, int L, int R, int l, int r) {
        if (L <= l && r <= R) {
            tx.sum = mmod((fstpow(2, r - l + 1) - 1) - tx.sum);
            tx.cnt = (r - l + 1) - tx.cnt;
            tx.lazy_flip = !tx.lazy_flip;
            return;
        }
        const int mid = l + r >> 1;
        pushdown(x, l, r, mid >= L, mid + 1 <= R);
        negupdate(x, l, r, mid >= L, mid + 1 <= R);
        if (mid >= L) (!tx.lc && (tx.lc = add_node(l, mid), true)), flip(tx.lc, L, R, l, mid);
        if (mid + 1 <= R) (!tx.rc && (tx.rc = add_node(mid + 1, r), true)), flip(tx.rc, L, R, mid + 1, r);
        update(x, l, r, mid >= L, mid + 1 <= R);
    }

    int count(int x, int L, int R, int l, int r) {
        if (L <= l && r <= R) {
            return tx.cnt;
        }
        const int mid = l + r >> 1;
        pushdown(x, l, r, mid >= L, mid + 1 <= R);
        int rtn = 0;
        if (mid >= L) (!tx.lc && (tx.lc = add_node(l, mid))), rtn += count(tx.lc, L, R, l, mid);
        if (mid + 1 <= R) (!tx.rc && (tx.rc = add_node(mid + 1, r))), rtn += count(tx.rc, L, R, mid + 1, r);
        return mmod(rtn);
    }

    int getsum(int x, int L, int R, int l, int r) {
        if (L <= l && r <= R) {
            return (ll)tx.sum * fstpow(2, R - r) % mod;
        }
        const int mid = l + r >> 1;
        pushdown(x, l, r, mid >= L, mid + 1 <= R);
        int rtn = 0;
        if (mid >= L) (!tx.lc && (tx.lc = add_node(l, mid))), rtn += getsum(tx.lc, L, R, l, mid);
        if (mid + 1 <= R) (!tx.rc && (tx.rc = add_node(mid + 1, r))), rtn += getsum(tx.rc, L, R, mid + 1, r);
        return mmod(rtn);
    }

    int traverse(int x, int L, int R, int l, int r) {
        if (L == l) {
            
        }
        return 0;
    }
} tree;

int bin_search(int lt, int rt, function<bool(int)> check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid))
            lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    preprocess();
    cin >> n >> m >> q;
    tree.construct(n);
    for (int i = 1; i <= m; ++i) {
        int l, r; cin >> l >> r;
        tree.flip(1, l, r, 1, n);
        #ifndef ONLINE_JUDGE
        // for (int i = 1; i <= min(n, 10); ++i) {
        //     cout << tree.count(1, i, i) << ' ';
        // }
        // cout << '\n';
        #endif
    }
    for (int i = 1; i <= q; ++i) {
        int l, r, k; cin >> l >> r >> k;
        
        auto check = [l, r, k](int pos) {
            int left_cnt = tree.count(1, l, pos, 1, n);
            return left_cnt + r - pos >= k;
        };
        int rigmost = bin_search(l, r, check);
        
        int left_cnt = (rigmost >= l ? tree.count(1, l, rigmost, 1, n) : 0);

        if (left_cnt >= k) {
            cout << ((fstpow(2, k) - 1) % mod + mod) % mod << '\n';
            continue;
        }

        int left_sum = ll(fstpow(2, left_cnt) - 1) * fstpow(2, k - left_cnt) % mod;
        int rig_sum = (rigmost < r ? tree.getsum(1, rigmost + 1, r, 1, n) : 0);
        int ans = mmod(left_sum + rig_sum);

        cout << (ans % mod + mod) % mod << '\n';
    }

    return 0;
}