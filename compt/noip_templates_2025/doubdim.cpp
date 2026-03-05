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
#include <cstring>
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

constexpr int maxn = 2000010;

int n, q;
int a[maxn];
struct Query {
    int qid, l, r, v;
} ques[maxn];

int ans[maxn];

struct TreeArr {
    int arr[maxn];
    constexpr int lowbit(int x) { return x & -x; }
    inline void add(int sx, int d) {
        for (int x = sx; x < maxn; x += lowbit(x))
            arr[x] += d;
    }
    inline int ask(int sx) {
        if (!sx) return 0;
        int rtn = 0;
        for (int x = sx; x; x -= lowbit(x))
            rtn += arr[x];
        return rtn;
    }
} tree;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> q;
    rep(i, 1, n) cin >> a[i];
    rep(i, 1, q) {
        int l, r, v;
        cin >> l >> r >> v;
        ques[i] = { i, l, r, v };
    }

    vector<int> ind_l, ind_r;
    rep(i, 1, q) ind_l.push_back(i), ind_r.push_back(i);
    sort(ind_l.begin(), ind_l.end(), [](auto& a, auto& b) { return ques[a].l < ques[b].l; });
    sort(ind_r.begin(), ind_r.end(), [](auto& a, auto& b) { return ques[a].r < ques[b].r; });

    int j;

    j = 1;
    for (int id : ind_l) {
        const int qid = ques[id].qid, l = ques[id].l, r = ques[id].r, v = ques[id].v;
        while (j <= n && j < l)
            tree.add(a[j], 1), ++j;
        ans[qid] -= tree.ask(v);
    }

    j = 1;
    memset(tree.arr, 0, sizeof(tree.arr));
    for (int id : ind_r) {
        const int qid = ques[id].qid, l = ques[id].l, r = ques[id].r, v = ques[id].v;
        while (j <= n && j <= r)
            tree.add(a[j], 1), ++j;
        ans[qid] += tree.ask(v);
    }

    rep(i, 1, q) cout << ans[i] << '\n';

    return 0;
}