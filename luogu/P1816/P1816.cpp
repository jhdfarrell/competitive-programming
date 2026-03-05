#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;

const int maxn = 100007;
const int logn = 20;

int n, m, st[maxn][logn];

inline void init() {
    for (int k = 1; k < logn; k++)
        for (int i = 1; i + (1 << k) - 1 <= n; i++)
            st[i][k] = min(st[i][k - 1], st[i + (1 << (k - 1))][k - 1]);
}

inline int query(int a, int b) {
    int lg = log2((b - a + 1));
    return min(st[a][lg], st[b - (1 << lg) + 1][lg]);
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d", &st[i][0]);
    init();
    int a, b;
    while (m--) {
        scanf("%d%d", &a, &b);
        printf("%d ", query(a, b));
    }

#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif

    return 0;
}