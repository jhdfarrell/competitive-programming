#include <cstdio>
#include <algorithm>
#define reg register
#ifndef ONLINE_JUDGE
// #define DEBUG
#endif

typedef unsigned long long ull;

constexpr int maxn = 100002;
constexpr int mod = 1000000007;

struct Node {
    ull f, g, pre;
    inline bool operator<(const Node &oth) const {
        return f - g < oth.f - oth.g;
    }
};


int a[maxn];
Node d[maxn];

inline int read() {
    reg int rtn = 0;
    reg char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = rtn * 10 + c - 48;
    return rtn;
}

inline int myMod(ull n) {
    if (n < mod)
        return n;
    n -= mod;
    if (n < mod)
        return n;
    return n % mod;
}

inline ull max(ull aa, ull bb) {
    return (aa > bb ? aa : bb);
}

inline int solve(int l, int r) {
    if (l == r) {
        return a[l];
    }
    
    reg int mid = l + r >> 1;
    reg ull sumG = 0;

    // dynamic plan
    d[mid].f = a[mid];
    d[mid].g = 0;
    if (mid - 1 >= l) {
        d[mid - 1].f = max(a[mid - 1], a[mid]);
        d[mid - 1].g = a[mid - 1];
    }
#ifdef DEBUG
    reg int i = mid;
    printf("%d: %d,%d\n", i, d[i].f, d[i].g);
    i = mid - 1;
    printf("%d: %d,%d\n", i, d[i].f, d[i].g);
#endif
    for (reg int i = mid - 2; i >= l; --i) {
        d[i].f = max(d[i + 1].f, d[i + 2].f + (ull)a[i]);
        d[i].g = max(d[i + 1].g, d[i + 2].g + (ull)a[i]);
#ifdef DEBUG
        printf("%d: %d,%d\n", i, d[i].f, d[i].g);
#endif
    }
    d[mid + 1].f = a[mid + 1];
    d[mid + 1].g = 0;
    sumG += d[mid + 1].g;
    if (mid + 2 <= r) {
        d[mid + 2].f = max(a[mid + 1], a[mid + 2]);
        d[mid + 2].g = a[mid + 2];
        sumG += d[mid + 2].g;
    }
#ifdef DEBUG
    i = mid + 1;
    printf("%d: %d,%d,%d\n", i, d[i].f, d[i].g, d[i].pre);
    i = mid + 2;
    printf("%d: %d,%d,%d\n", i, d[i].f, d[i].g, d[i].pre);
#endif
    for (reg int i = mid + 3; i <= r; ++i) {
        d[i].f = max(d[i - 1].f, d[i - 2].f + a[i]);
        d[i].g = max(d[i - 1].g, d[i - 2].g + a[i]);
        sumG += d[i].g;
#ifdef DEBUG
        printf("%d: %d,%d\n", i, d[i].f, d[i].g);
#endif
    }
    std::sort(d + mid + 1, d + r + 1);
    d[mid].pre = 0;
    d[mid + 1].pre = d[mid + 1].f - d[mid + 1].g;
    for (reg int i = mid + 2; i <= r; ++i) {
        d[i].pre = d[i - 1].pre + d[i].f - d[i].g;
    }
#ifdef DEBUG
    for (reg int i = mid + 1; i <= r; ++i)
        printf("%lld ", d[i].f - d[i].g);
    printf("\n");
#endif

    // solve
    reg int ans = 0;
    reg int lt, rt, md, ck;
    for (reg int i = l; i <= mid; ++i) {
        lt = mid + 1, rt = r;
        while (lt <= rt) {
            md = lt + rt >> 1;
            ck = (d[md].f - d[md].g > d[i].f - d[i].g);
#ifdef DEBUG
            printf("%d %d %d\n", md, d[md].f - d[md].g, d[i].f - d[i].g);
#endif
            if (ck) {
                rt = md - 1;
            } else {
                lt = md + 1;
            }
        }
        ++rt;
        
        ans = myMod(ans + myMod(myMod(myMod((d[i].f - d[i].g) * (rt - mid - 1)) + d[r].pre - d[rt - 1].pre) + d[i].g * (r - mid) + sumG));
        
#ifdef DEBUG
        printf("%d,%d %d %d %d\n", (d[i].f - d[i].g), (rt - mid - 1), d[r].pre - d[rt - 1].pre, d[i].g * (r - mid), sumG);
        printf("%d %d\n", rt, ans);
#endif
    }

#ifdef DEBUG
    printf("%d %d %d\n", l, r, ans);
#endif
    
    return myMod(myMod(solve(l, mid) + solve(mid + 1, r)) + ans);
}

int main() {
    reg int n;
    n = read();
    for (reg int i = 1; i <= n; ++i) {
        a[i] = read();
    }
    reg int out = solve(1, n);
    printf("%d", out);

#ifndef ONLINE_JUDGE
    while (1);
#endif
}