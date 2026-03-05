#include <iostream>
#include <cstdio>
#include <algorithm>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 30000, maxx = 100000, offset = 100001, ext = 10, inf = 0x3f3f3f3f;
// constexpr int maxn = 10, maxx = 10, offset = 10, ext = 10, inf = 0x3f3f3f3f;

void myAssert(const bool exp, const char *str) {
    if (!exp) {
        cout << str;
        exit(0);
    }
}

struct Tree {
    #define TX nodes[x]
    #define LC nodes[x<<1]
    #define RC nodes[x<<1|1]
    struct Node {
        bool empty;
        int l, r, mn;
    } nodes[(maxx + offset << 2) + ext];
    inline void pushup(int x) {
        TX = { false, LC.l, RC.r, min(LC.mn, RC.mn) };
    }
    inline void pushdown(int x) {
        if (TX.empty) {
            LC.mn = RC.mn = inf;
            LC.empty = RC.empty = true;
            TX.empty = false;
        }
    }
    void construct(int x, int L, int R) {
        if (L == R) {
            TX = { false, L, R, inf };
            return;
        }
        construct(x << 1, L, L + R >> 1);
        construct(x << 1 | 1, (L + R >> 1) + 1, R);
        pushup(x);
    }
    void clear(int x, int L, int R) {
        myAssert(TX.r >= L && TX.l <= R, "clear: wrong range\n");
        if (L <= TX.l && TX.r <= R) {
            TX.empty = true;
            TX.mn = inf;
            return;
        }
        pushdown(x);
        if (LC.r >= L) clear(x << 1, L, R);
        if (RC.l <= R) clear(x << 1 | 1, L, R);
        pushup(x);
    }
    void edit(int x, int targ, int val) {
        if (TX.l == TX.r) {
            myAssert(TX.l == targ, "edit: wrong range\n");
            nodes[x].mn = val;
            return;
        }
        pushdown(x);
        myAssert((LC.r >= targ) ^ (RC.l <= targ), "edit: wrong recursion\n");
        if (LC.r >= targ) edit(x << 1, targ, val);
        else edit(x << 1 | 1, targ, val);
        pushup(x);
    }
    int query(int x, int L, int R) {
        myAssert(TX.r >= L && TX.l <= R, "query: wrong range\n");
        if (L <= TX.l && TX.r <= R) {
            return TX.mn;
        }
        pushdown(x);
        int rtn = inf;
        if (LC.r >= L) rtn = min(query(x << 1, L, R), rtn);
        if (RC.l <= R) rtn = min(query(x << 1 | 1, L, R), rtn);
        return rtn;
    }
} treeP, treeN;

int l[maxn + ext], r[maxn + ext];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, s; cin >> n >> s;
    s += offset;
    treeP.construct(1, 1, maxx + offset);
    treeN.construct(1, 1, maxx + offset);
    for (int i = n; i; --i)
        cin >> l[i] >> r[i],
        l[i] += offset, r[i] += offset;
    treeP.edit(1, s, +s);
    treeN.edit(1, s, -s);
    for (int i = 1; i <= n; ++i) {
        if (l[i] == r[i]) {
            const int cst = treeP.query(1, l[i], l[i]) - l[i];
            treeP.clear(1, l[i], l[i]);
            treeN.clear(1, l[i], r[i]);
            treeP.edit(1, l[i], cst + l[i]);
            treeN.edit(1, l[i], cst - l[i]);
            continue;
        }
        const int lcst = treeP.query(1, l[i], r[i] - 1) - l[i];
        const int rcst = treeN.query(1, l[i] + 1, r[i]) + r[i];
        treeP.clear(1, l[i], r[i]);
        treeN.clear(1, l[i], r[i]);
        treeP.edit(1, l[i], lcst + l[i]);
        treeN.edit(1, l[i], lcst - l[i]);
        treeP.edit(1, r[i], rcst + r[i]);
        treeN.edit(1, r[i], rcst - r[i]);
    }
    const int fr = treeP.query(1, offset, maxx + offset) - offset;
    const int fl = treeN.query(1, 1, offset) + offset;
    cout << min(fl, fr);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}