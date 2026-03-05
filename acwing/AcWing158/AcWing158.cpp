#include <cstdio>
#include <algorithm>
#define reg register

constexpr int maxn = 2000010;

int a[maxn];

int main() {
    reg char c;
    reg int n = 0, m1 = 0, m2 = 0;
    for (c = getchar(); c >= '0' && c <= '9'; c = getchar())
        m1 ^= (a[++n] = c - 48);
    for (reg int i = n + 1, ln = n << 1, nn = 1; i <= ln; ++i, ++nn)
        a[i] = a[nn];
    for (; c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        m2 ^= c - 48;
    if (m1 == m2) {
        puts("Yes");
        reg int i, j, k;
        for (i = 1, j = 2, k = 0; i <= n && j <= n; ) {
            if (a[i + k] < a[j + k])
                j = std::max(i, j) + k + 1, k = 0;
            else if (a[i + k] > a[j + k])
                i = std::max(i, j) + 1, k = 0;
            else ++k;
            if (k == n)
                j += k, k = 0;
        }
        for (i = std::min(i, j), j = 1; j <= n; ++i, ++j)
            putchar(a[i] + 48);
    } else puts("No");

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}