#include <cstdio>
#define reg register
// #define DEBUG

constexpr int maxp = 2000;
constexpr int ninf = -0x80000000 + 2000000;

inline int read() {
    reg int rtn = 0;
    reg char c;
    for (c = getchar(); c < '0' || c > '9'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar())
        rtn = (rtn << 3) + (rtn << 1) + c - 48;
    return rtn;
}

inline int max(int aa, int bb) {
    return aa > bb ? aa : bb;
}

int dp[maxp + 10][maxp + 10], mono[maxp + 10][2];

int main() {
    reg int T, p, w, ap, bp, as, bs, top, but, tmp;

    T = read(); p = read(); w = read() + 1;
    for (reg int i = 1; i <= p; ++i)
        dp[0][i] = ninf;
    dp[0][0] = 0;
    for (reg int i = 1; i <= T; ++i) {
        ap = read(); bp = read(); as = read(); bs = read();
        for (reg int j = 0; j <= as; ++j) {
            dp[i][j] = max(dp[i - 1][j], -ap * j);
        }
        for (reg int j = as + 1; j <= p; ++j)
            dp[i][j] = dp[i - 1][j];
        if (i >= w + 1) {
            but = 1; top = 0; mono[1][1] = ninf;
            for (reg int j = 0; j <= p; ++j) {
                dp[i][j] = max(dp[i][j], mono[but][1] - j * ap);
                if (top && mono[but][0] == j - as) ++but;
                for (tmp = dp[i - w][j] + j * ap; ~(top - but) && mono[top][1] <= tmp; --top);
                mono[++top][0] = j; mono[top][1] = tmp;
            }
            but = 1; top = 0; mono[1][1] = ninf;
            for (reg int j = p; ~j; --j) {
                dp[i][j] = max(dp[i][j], mono[but][1] - j * bp);
                if (top && mono[but][0] == j + bs) ++but;
                for (tmp = dp[i - w][j] + j * bp; ~(top - but) && mono[top][1] <= tmp; --top);
                mono[++top][0] = j; mono[top][1] = tmp;
            }
        }
#ifdef DEBUG
        for (reg int j = 0; j <= p; ++j)
            printf("%d %d %d\n", i, j, dp[i][j]);
        printf("\n");
#endif
    }
    printf("%d", dp[T][0]);

#ifndef ONLINE_JUDGE
    while (1);
#endif

    return 0;
    }