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
#include <cstring>
#include <cassert>
using namespace std;
typedef long long ll;

constexpr int mod = 998244353;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}
inline int mmod(const ll x) {
    return x < mod ? x >= 0LL ? x : x + mod >= 0LL ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int maxn = 300010;

#define tx nodes[x]
#define lc nodes[x<<1]
#define rc nodes[x<<1|1]
struct SegTree {
    struct Node {
        bool lazy;
        int l, r;
        int num, lazy_mult;
        Node() {}
        Node(int l, int r) : lazy(false), l(l), r(r), num(0), lazy_mult(0) {}
    } nodes[maxn * 4];

    void pushup(int x) {
        assert(tx.lazy_mult == 0);
        tx.num = mmod(lc.num + rc.num);
    }

    void pushdown(int x) {
        if (tx.lazy) {
            lc.num = mmod((ll)lc.num * tx.lazy_mult), rc.num = mmod((ll)rc.num * tx.lazy_mult);
            if (lc.lazy)
                lc.lazy_mult = mmod(lc.lazy_mult * (ll)tx.lazy_mult);
            else
                lc.lazy_mult = tx.lazy_mult;
            if (rc.lazy)
                rc.lazy_mult = mmod(rc.lazy_mult * (ll)tx.lazy_mult);
            else
                rc.lazy_mult = tx.lazy_mult;
            lc.lazy = rc.lazy = true;
            tx.lazy_mult = 0;
            tx.lazy = false;
        }
    }

    void construct(int x, int L, int R) {
        tx = Node(L, R);
        if (L == R) {
            return;
        }
        const int mid = L + R >> 1;
        construct(x << 1, L, mid);
        construct(x << 1 | 1, mid + 1, R);
    }

    void add(int x, int id, int num) {
        if (x == 1)
            ++id;
        if (tx.l == tx.r && tx.l == id) {
            tx.num = mmod(tx.num + num);
            return;
        }
        pushdown(x);
        if (lc.r >= id)
            add(x << 1, id, num);
        else
            add(x << 1 | 1, id, num);
        pushup(x);
    }

    int ask(int x, int id) {
        if (x == 1)
            ++id;
        if (tx.l == tx.r && tx.l == id) {
            return tx.num;
        }
        pushdown(x);
        if (lc.r >= id)
            return ask(x << 1, id);
        else
            return ask(x << 1 | 1, id);
    }

    void times(int x, int geq, int num) {
        if (x == 1)
            ++geq;
        if (tx.l >= geq) {
            tx.num = mmod((ll)tx.num * num);
            if (tx.lazy)
                tx.lazy_mult = mmod((ll)tx.lazy_mult * num);
            else
                tx.lazy_mult = num;
            tx.lazy = true;
            return;
        }
        pushdown(x);
        if (lc.r >= geq)
            times(x << 1, geq, num);
        times(x << 1 | 1, geq, num);
        pushup(x);
    }
} dp;

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    dp.construct(1, 1, maxn - 1);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];

        auto check = [&n](const vector<int>& a, const vector<int>& target) {
            unordered_map<int, int> val_to_ind;
            for (int i = 1; i < target.size(); ++i) {
                val_to_ind[target[i]] = i;
            }

            dp.times(1, 0, 0);
            dp.add(1, 0, 1);
            vector<int> fin(n + 1, 0);

            for (int i = 1; i <= n; ++i) {
                const int fst_geq = lower_bound(target.begin() + 1, target.end(), a[i]) - target.begin();
                dp.times(1, fst_geq, 2);
                if (val_to_ind[a[i]]) {
                    const int lst = dp.ask(1, val_to_ind[a[i]] - 1);
                    dp.add(1, val_to_ind[a[i]], lst);
                }
                fin[i] = dp.ask(1, target.size() - 1);
            }

            return fin;
        };

        vector<int> a_rev = a;
        vector<int> target(1, 0), target_rev(1, 0);
        reverse(a_rev.begin() + 1, a_rev.end());
        for (int i = 1, cur = 0; i <= n; ++i) {
            if (a[i] > cur) {
                target.push_back(a[i]);
                cur = a[i];
            }
        }
        for (int i = n, cur = 0; i >= 1; --i) {
            if (a[i] > cur) {
                target_rev.push_back(a[i]);
                cur = a[i];
            }
        }
        target_rev.pop_back();

        vector<int> fin = check(a, target);
        vector<int> fin_rev = check(a_rev, target_rev);

        int max_val = 0;
        for (int i = 1; i <= n; ++i)
            max_val = max(max_val, a[i]);

        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (a[i] == max_val) {
                const int lft = mmod(fin[i] - fin[i - 1]);
                const int rig = fin_rev[n - i + 1];
                const int cur = mmod((ll)lft * rig);
                ans = mmod(ans + cur);
            }
        }
        cout << ans << '\n';
    }

    return 0;
}