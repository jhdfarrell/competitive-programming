#include <cstdio>
#include <cstdlib>
#define int long long
using namespace std;

int a, b, p;

signed main() {
    scanf("%d%d%d", &a, &b, &p);
    if (!b) {
        printf("%d^%d mod %d=%d", a, b, p, 1);
        return 0;
    }
    int pa = 1;
    printf("%d^%d mod %d=", a, b, p);
    while (b > 1) {
        if (b & 1)
            pa = pa * a % p;
        a = a * a % p,
        b >>= 1;
    }
    printf("%d", a * pa % p);

#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif
    
    return 0;
}