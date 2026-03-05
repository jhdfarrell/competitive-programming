#include <cstdio>
#include <algorithm>
using namespace std;

const int maxn = 200007;

int vis[maxn];
int n, L, R, ans, a[maxn], que[maxn][2], dp[maxn];

inline int lowbit(int x) {
    return x & -x;
}

inline void add(int x, int a) {
    for (; x <= n; x += lowbit(x))
        vis[x] += a;
}

inline int query(int x) {
    int rtn = 0;
    for (; x >= 1; x -= lowbit(x))
        rtn += vis[x];
    return rtn;
}

int main() {
    scanf("%d%d%d", &n, &L, &R);
    n++;
    
    for (register int i = 1; i <= n; i++)
        scanf("%d", &a[i]);

    register int l = 1, r = 0;
    add(1, 1), add(2, -1), ans = -0x80000000;
    for (register int i = 1; i <= n; i++) {
        if (!query(i))
            continue;
        add(i + L, 1), add(i + R + 1, -1);
        while (l <= r && que[l][0] < i - R + L)
            l++;
        while (l <= r && que[r][1] <= dp[i] + a[i])
            r--;
        r++;
        que[r][0] = i, que[r][1] = dp[i] + a[i];
        dp[i + L] = que[l][1];

        if (i + R > n)
            ans = max(ans, que[r][1]);

        // printf("%d-%d: %d\n", que[l][0], que[r][0], que[r][1]);
    }

    printf("%d", ans);
    
#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif
    
    return 0;
}