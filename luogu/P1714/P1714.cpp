#include <iostream>
using namespace std;

const int maxn = 500007;

int n, m, ans, a[maxn];

int main() {
    scanf("%d%d", &n, &m);
    register int i;
    for (i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    register int l = 1, r = 1, f = 0, cur = a[1];
    for (i = 2; i <= m; i++) {
        f += a[i];
        if (f >= 0) {
            cur += f;
            r = i;
            f = 0;
        }
        ans = max(ans, cur);
        // printf("%d %d %d %d\n", l, r, cur, f);
    }
    for (l = 2; l <= n; l++) {
        cur -= a[l - 1];
        if (l > r) {
            r = l;
            f -= a[l];
            cur += a[l];
        }
        if (l + m - 1 <= n) {
            f += a[l + m - 1];
            if (f >= 0) {
                cur += f;
                r = l + m - 1;
                f = 0;
            }
        }
        ans = max(ans, cur);
        // printf("%d %d %d %d\n", l, r, cur, f);
    }
    printf("%d", ans);
#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif
    return 0;
}