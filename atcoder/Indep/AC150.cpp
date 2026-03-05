#include <cstdio>
#define reg register

int stk_ind[100010];
char stk[100010];

inline int max(int aa, int bb) {
    return aa > bb ? aa : bb;
}
inline char rev(char &a) {
    return a == ')' ? '(' : (a == ']' ? '[' : (a == '}' ? '{' : '0'));
}

int main() {
    reg char c;
    reg int top = 0, ans = 0;
    for (reg int i = 1; (c = getchar()) != EOF; ++i) {
        if (top && stk[top] == rev(c)) --top;
        else stk[++top] = c, stk_ind[top] = i;
        ans = max(ans, i - stk_ind[top]);
    }
    printf("%d", ans);

#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
}