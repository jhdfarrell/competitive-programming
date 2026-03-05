#include <cstdio>
#define reg register

constexpr int maxn = 1010;

int a[maxn], rb[maxn], mono[maxn];

inline int max(int aa, int bb) {
    return aa > bb ? aa : bb;
}

int main() {
    reg int n, m, top, tmp, ans = 0;
    scanf("%d%d", &n, &m);
    getchar();
    for (; n--; ) {
        top = 0;
        for (reg int j = 1; j <= m; ++j) {
            for (tmp = getchar(); tmp != 'F' && tmp != 'R'; tmp = getchar());
            a[j] = tmp == 'F' ? a[j] + 1 : 0;
            getchar();
            for (; top && a[mono[top]] > a[j]; --top)
                rb[mono[top]] = j - 1;
            mono[++top] = j;
        }
        for (; top; --top)
            rb[mono[top]] = m;
        for (reg int j = m; j; --j) {
            for (; top && a[mono[top]] > a[j]; --top) {
                ans = max(ans, (rb[mono[top]] - j) * a[mono[top]]);
            }
            mono[++top] = j;
        }
        for (; top; --top)
            ans = max(ans, rb[mono[top]] * a[mono[top]]);
    }
    printf("%d", (ans << 1) + ans);

#ifndef ONLINE_JUDGE
    while (1);
#endif
}