#include <cstdio>
#include <algorithm>
#include <iostream>

using namespace std;

typedef unsigned long long ULL;

ULL n, k, exp[65];

void solve(ULL n, ULL k) {
    if (n == 1) {
        printf("%d", k);
    } else if (k <= exp[n-1]) {
        printf("0");
        solve(n - 1, k);
    } else {
        printf("1");
        solve(n - 1, exp[n] - k);
    }
}

inline ULL read() {
    ULL rtn = 0;
    char c;
    do c = getchar();
    while (c < '0' || c>'9');
    while (c >= '0' && c <= '9')
        rtn = rtn * 10 + (c - '0'),
        c = getchar();
    return rtn;
}

int main() {
    for (int i = 0; i < 65; i++)
        exp[i] = ~ULL(0) >> (64 - i);
    scanf("%lld", &n);
    k = read();
    solve(n, k);

#ifndef ONLINE_JUDGE
    system("pause");
#endif
    
    return 0;
}