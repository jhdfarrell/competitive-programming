#include <cstdio>
#include <algorithm>

using namespace std;

const int maxn = 1100007, inf = 1 << 20;

int n, k, unp[maxn << 2];

int main() {
    scanf("%d%d", &n, &k);
    for (int i = 1, a; i <= n; i++) {
        scanf("%d", &a);
        int down = 0, up = inf, x = 0;
        for (int t = 20; t >= 0; t--) {
            // printf("%d %d %d %d %d\n", a, t, k & (1 << t), a & (1 << t), x);
            if (k & (1 << t)) {
                if (~a & (1 << t)) {
                    x += 1 << t;
                }
            } else {
                if (a & (1 << t)) {
                    unp[x]++;
                    unp[x + (1 << t)]--;
                    x += 1 << t;
                } else {
                    unp[x + (1 << t)]++;
                    unp[x + (1 << (t + 1))]--;
                }
            }
        }
        // printf("%d: %d\n", a, x);
    }

    int ans = 0;
    for (int t = 0; t <= (1 << 20); t++) {
        if (t)
            unp[t] += unp[t - 1];
        // if (t <= 10)
        //     printf("%d\n", unp[t]);
        ans = max(ans, n - unp[t]);
    }

    printf("%d", ans);

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}