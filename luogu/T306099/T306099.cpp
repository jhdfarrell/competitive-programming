#include <cstdio>
#include <algorithm>
#include <cmath>

using namespace std;

typedef long long LL;

const int maxn = 1000007;

int n;
LL a[maxn];

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
    }

    LL down = ceil(sqrt(a[1] << 1));
    down *= down;
    if (down == a[1] << 1) {
        printf("0\n");
        for (int i = 1; i <= n; i++)
            printf("%lld ", a[i]);
    } else {
        printf("%d\n", n >> 1);
        for (int i = 1; i <= n; i++)
            printf("%lld ", (i & 1 ? a[i] : down - a[i]));
    }

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}