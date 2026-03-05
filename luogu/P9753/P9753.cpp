#include <cstdio>
#include <cstring>
#define reg register

typedef unsigned long long ull;

constexpr int maxn = 2000000;

int a[maxn + 10], stk[maxn + 10], ans[maxn + 10];

int main() {
    reg int n;
    
    scanf("%d", &n); getchar();
    for (reg int i = 1; i <= n; ++i)
        a[i] = getchar();

    reg int top;
    reg ull out_ans = 0;
    for (reg int st = n, tmp; st; --st) {
        stk[0] = 0;
        top = 1, tmp = 0;
        for (reg int i = st; i <= n; ++i) {
            if (top == 1 && ans[i]) {
                tmp += ans[i];
                break;
            }
            if (top == 1 && !ans[i] && i != st) {
                break;
            }
            if (top > 1 && stk[top] == a[i]) {
                tmp += (--top == 1);
            } else {
                stk[++top] = a[i];
            }
        }
        out_ans += (ans[st] = tmp);
    }

    printf("%llu", out_ans);

#ifndef ONLINE_JUDGE
    while (1);
#endif
    
    return 0;
}