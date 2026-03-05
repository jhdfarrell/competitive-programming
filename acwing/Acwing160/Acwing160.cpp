#include <cstdio>
#include <algorithm>
#include <cstring>
#define reg register

constexpr int maxn = 200010;

char stra[maxn], strb[maxn];

int nxt[maxn], ln[maxn];
inline void kmp(int &n, int &m) {
    memset(nxt, -1, sizeof(nxt));
    for (reg int i = 1, match = -1; i < m; ++i) {
        for (; (~match) && strb[match + 1] != strb[i]; match = nxt[match]);
        if (strb[match + 1] == strb[i])
            nxt[i] = ++match;
    }
    for (reg int i = 0, match = -1; i < n; ++i) {
        for (; (~match) && strb[match + 1] != stra[i]; match = nxt[match]);
        if (strb[match + 1] == stra[i])
            ++match + 1;
        ++ln[match + 1];
    }
}

inline void calcCrossSuf(int &m) {
    for (reg int i = m - 1; ~i; --i)
        ln[nxt[i] + 1] += ln[i + 1];
}

int main() {
    reg int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    scanf("%s%s", &stra, &strb);
    kmp(n, m);
    calcCrossSuf(m);
    for (; q--; ) {
        scanf("%d", &n);
        printf("%d\n", ln[n] - ln[n + 1]);
    }

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}