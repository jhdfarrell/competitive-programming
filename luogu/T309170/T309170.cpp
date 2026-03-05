#include <cstdio>
#include <cmath>
#include <algorithm>

using namespace std;

typedef long long LL;

int q, op, n, x;

int main() {
    scanf("%d", &q);

    while (q--) {
        scanf("%d%d%d", &op, &n, &x);
        if (op == 1) {
            int s = x - n + 2;
            if (s <= 0) {
                printf("-1");
            } else {
                printf("%d %d ", s, s);
                for (int i = 3; i <= n; i++)
                    printf("%d ", 1);
            }
        } else {
            int s = x - n + 2;
            if (s <= 0) {
                printf("-1");
            } else {
                printf("%d %d ", s, 1);
                for (int i = 3; i <= n; i++)
                    printf("%d ", 1);
            }
        }
        printf("\n");
    }

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}