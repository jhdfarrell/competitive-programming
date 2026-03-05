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
#define int ll

// #define ONLINE_JUDGE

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

#define tx nodes[x]
#define lc nodes[x<<1]
#define rc nodes[x<<1|1]
struct SegTreeLg {
    struct Node {
        int l, r, mx;
        ll sum;
    } nodes[maxn * 4];

    inline void pushup(int x) {
        tx.mx = max(lc.mx, rc.mx);
        tx.sum = lc.sum + rc.sum;
    }

    void construct(int x, int L, int R) {
        tx.l = L, tx.r = R;
        if (L == R) {
            tx.mx = tx.sum = lg[L];
        } else {
            const int mid = L + R >> 1;
            construct(x << 1, L, mid);
            construct(x << 1 | 1, mid + 1, R);
            pushup(x);
        }
    }

    void add(int x, int pos) {
        if (tx.l == tx.r) {
            assert(tx.l == pos);
            ++tx.mx, ++tx.sum;
        } else {
            if (lc.r >= pos)
                add(x << 1, pos);
            else
                add(x << 1 | 1, pos);
            pushup(x);
        }
    }

    int first_higher(int x, int L, int R, int ref) {
        if (L > R || tx.mx <= ref)
            return R + 1;
        if (tx.l == tx.r) {
            return tx.l;
        } else {
            int rtn = R + 1;
            if (lc.r >= L && lc.mx > ref)
                rtn = min(rtn, first_higher(x << 1, L, R, ref));
            if (rtn == R + 1 && rc.l <= R && rc.mx > ref)
                rtn = min(rtn, first_higher(x << 1 | 1, L, R, ref));
            return rtn;
        }
    }

    ll get_sum(int x, int L, int R) {
        if (L > R)
            return 0LL;
        if (tx.l == tx.r) {
            return tx.sum;
        } else {
            ll sum = 0LL;
            if (lc.r >= L)
                sum += get_sum(x << 1, L, R);
            if (rc.l <= R)
                sum += get_sum(x << 1 | 1, L, R);
            return sum;
        }
    }
} tree_lg;

int next_decreased_align_array[maxn], last_decreased_align_array[maxn], id_decreased[maxn];
ll pres_decreased_byid[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> q;
    // assert(n <= 100000 && q <= 100000);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        // assert(1 <= a[i] && a[i] <= 1000000000);
    }

    for (int i = 1; i <= n; ++i) {
        const int floor_log_ai = floor_log(a[i]);
        lg[i] = floor_log_ai;
        aligned[i] = (a[i] << (30 - floor_log_ai));
    }

    next_decreased_align_array[n + 1] = n + 1;
    for (int i = n; i >= 1; --i) {
        if (i > 1 && aligned[i] < aligned[i - 1]) {
            next_decreased_align_array[i] = i;
        } else {
            next_decreased_align_array[i] = next_decreased_align_array[i + 1];
        }
    }
    last_decreased_align_array[0] = 0;
    int cnt_decreased_id = 0;
    for (int i = 1; i <= n; ++i) {
        if (next_decreased_align_array[i] == i)
            last_decreased_align_array[i] = i,
            id_decreased[i] = ++cnt_decreased_id,
            pres_decreased_byid[cnt_decreased_id] = pres_decreased_byid[cnt_decreased_id - 1] + i;
        else
            last_decreased_align_array[i] = last_decreased_align_array[i - 1];
    }

    tree_lg.construct(1, 1, n);

    for (int i = 1; i <= q; ++i) {
        int tp;
        cin >> tp;
        if (tp == 1) {
            int x;
            cin >> x;
            ++lg[x];
            tree_lg.add(1, x);
        } else {
            int l, r;
            cin >> l >> r;

            int ans = 0;

            for (int j = l + 1, mx_lg = lg[l], mx_align = aligned[l], iter_loop = 0; j <= r; ) {
                int next_higher_lg = tree_lg.first_higher(1, j, r, mx_lg);
                int next_decreased_align = next_decreased_align_array[j];

                ++iter_loop;
                assert(iter_loop <= r - l);

                if (next_higher_lg > r && next_decreased_align > r) {
                    const int sum_lg_i_to_r = tree_lg.get_sum(1, j, r);
                    ans += mx_lg * ll(r - j + 1) - sum_lg_i_to_r;
                    break;
                }

                if (next_decreased_align < next_higher_lg) {
                    next_higher_lg = min(next_higher_lg, r + 1);
                    const int last_decreased_align = last_decreased_align_array[next_higher_lg - 1];
                    const int next_decreased_id = id_decreased[next_decreased_align];
                    const int last_decreased_id = id_decreased[last_decreased_align];
                    const int m = last_decreased_id - next_decreased_id + 1;

                    const int sum_lg_i_til_next_higher_lg = tree_lg.get_sum(1, j, next_higher_lg - 1);;
                    const int all_cont = (ll)mx_lg * (next_higher_lg - j) + m + (ll(m) * (next_higher_lg - 1LL) - pres_decreased_byid[last_decreased_id] + pres_decreased_byid[next_decreased_id - 1]) - sum_lg_i_til_next_higher_lg;
                    ans += all_cont;

                    mx_lg += m;
                    mx_align = aligned[next_higher_lg - 1];

                    j = next_higher_lg;

                    // ans -= all_cont;
                    // mx_lg -= m;

                    // for (; next_decreased_align <= r && id_decreased[next_decreased_align] <= last_decreased_id; next_decreased_align = next_decreased_align_array[next_decreased_align + 1]) {
                    //     const int sum_lg_i_til_next_decreased_align = tree_lg.get_sum(1, j, next_decreased_align - 1);
                    //     ans += mx_lg * ll(next_decreased_align - j) - sum_lg_i_til_next_decreased_align;

                    //     const int cont = mx_lg - lg[next_decreased_align] + 1;
                    //     ans += cont;
                    //     mx_lg = mx_lg + 1;
                    //     mx_align = aligned[next_decreased_align];

                    //     j = next_decreased_align + 1;
                    // }

                    // ll old_ans = ans;
                    // while (next_decreased_align < next_higher_lg) {
                    //     const int sum_lg_i_til_next_decreased_align = tree_lg.get_sum(1, j, next_decreased_align - 1);
                    //     ans += mx_lg * ll(next_decreased_align - j) - sum_lg_i_til_next_decreased_align;

                    //     const int cont = mx_lg - lg[next_decreased_align] + 1;
                    //     ans += cont;
                    //     mx_lg = mx_lg + 1;
                    //     mx_align = aligned[next_decreased_align];

                    //     j = next_decreased_align + 1;

                    //     next_decreased_align = next_decreased_align_array[j];
                    // }
                    // assert(ans - old_ans == all_cont);
                } else {
                    const int sum_lg_i_til_next_higher_lg = tree_lg.get_sum(1, j, next_higher_lg - 1);
                    const int cont = mx_lg * ll(next_higher_lg - j) - sum_lg_i_til_next_higher_lg;
                    ans += cont;

                    mx_lg = lg[next_higher_lg];
                    mx_align = aligned[next_higher_lg];

                    j = next_higher_lg + 1;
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

// 10 7
// 5 2 7 3 2 9 6 3 3 5
// 1 4
// 1 6
// 1 3
// 1 7
// 2 1 10
// 1 1
// 2 1 10
