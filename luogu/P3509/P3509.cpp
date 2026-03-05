#include <cstdio>
#include <algorithm>

using namespace std;

typedef long long LL;

const int maxn = 1000007, mlg = 62;

int n, k;
LL m, a[maxn], kn[maxn][2], ans[maxn];

void kNear() {
    int l = 1, r = k + 1;
    for (int i = 1; i <= n; i++) {
        while (r < i || r < n && a[r + 1] - a[i] < a[i] - a[l])
            l++, r++;
        ans[i] = i;
        kn[i][0] = a[i] - a[l] >= a[r] - a[i] ? l : r;
        // printf("%d ", kn[i][0]);
        if (m & 1)
            ans[i] = kn[i][0];
    }
}
// 5 2 1
// 3 4 5 6 7

void doub() {
    for (int k = 1; k < mlg; k++) {
        for (int i = 1; i <= n; i++)
            kn[i][1] = kn[kn[i][0]][0];
        for (int i = 1; i <= n; i++) {
            if (m & (LL(1) << LL(k)))
                ans[i] = kn[ans[i]][1];
            // printf("%d,%d\n", k, m & (LL(1) << LL(k)));
            kn[i][0] = kn[i][1];
        }
    }
}

signed main() {
    scanf("%d%d%lld", &n, &k, &m);

    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    kNear();
    doub();

    for (int i = 1; i <= n; i++)
        printf("%lld ", ans[i]);

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}