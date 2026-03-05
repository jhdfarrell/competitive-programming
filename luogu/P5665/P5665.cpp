#include <cstdio>
#define reg register

typedef unsigned long long ull;

constexpr int maxn = 40000002;
constexpr int maxnhf = maxn / 3;

int p[maxn], que_ind[maxn];
ull pre[maxn], que[maxnhf];
__int128 dp[maxnhf];

template <typename T>
inline T read() {
    reg T rtn = 0;
    reg char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = rtn * 10 + c - 48;
    return rtn;
}
inline void write(__int128 out) {
    reg unsigned __int128 cur = (__int128)100000000000000000 * (__int128)10000000000000000;
    for (; cur / 10 && !((out / cur) % 10); cur /= 10);
    for (; cur; cur /= 10)
        putchar((out / cur) % 10 + 48);
}

template <typename T>
inline T MOD(T a) {
    for (; a >= maxnhf; a -= maxnhf);
    return a;
}

int main() {
    reg int n = read<int>(), type = read<int>();
    if (!type) {
        for (reg int i = 1; i <= n; ++i)
            pre[i] = pre[i - 1] + read<int>();
    } else {
        reg int x, y, z, m, p, l, r, pp;
        constexpr int mod = 1 << 30;
        x = read<int>(); y = read<int>(); z = read<int>(); pre[1] = read<int>(); pre[2] = read<int>(); m = read<int>();
        for (reg int i = 3; i <= n; ++i)
            pre[i] = (x * (ull)pre[i - 1] + y * (ull)pre[i - 2] + z) % mod;
        pp = 1;
        for (; m--; ) {
            p = read<int>(); l = read<int>(); r = read<int>();
            for (; pp <= p; ++pp)
                pre[pp] = pre[pp - 1] + (pre[pp] % (r - l + 1)) + l;
        }
    }

    reg int top = 0, cur = 0;
    reg ull tmp;
    p[1] = 0; dp[1] = pre[1] * (__int128)pre[1];
    for (reg int i = 2, j = 0; i <= n; ++i) {
        tmp = (pre[i - 1] << 1) - pre[p[i - 1]];
        for (; top && que[MOD(top)] >= tmp; --top);
        que_ind[++top] = i - 1;
        que[MOD(top)] = tmp;
        for (; que[MOD(cur)] <= pre[i] && cur <= top; ++cur);
        p[i] = que_ind[cur - 1];
        dp[MOD(i)] = dp[MOD(p[i])] + (pre[i] - pre[p[i]]) * __int128(pre[i] - pre[p[i]]);
        // write(dp[i]);cout << ' ' << p[i] << '\n';
    }
    
    write(dp[MOD(n)]);
    
#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}