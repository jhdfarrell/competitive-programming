#include <cstdio>
#define reg register

constexpr int maxn = 10010;
constexpr int maxm = 85;

char arr[maxn][maxm];
int nxt_col[maxm];
int nxt_row[maxn];

inline int max(int a, int b) {
    return a > b ? a : b;
}
inline int min(int a, int b) {
    return a < b ? a : b;
}
inline int gcdmod(int &a, int &b) {
    a -= b;
    if (a < b)
        return a;
    else return a % b;
}
inline int gcd(int a, int b) {
    if (!b) return a;
    return gcd(b, gcdmod(a, b));
}

int main() {
    reg int n, m;
    reg char c;
    
    scanf("%d%d", &n, &m);
    reg int fac_rows = 1, tmp = 0;
    for (reg int i = 1, match; i <= n; ++i) {
        for (c = getchar(); c < 'A' || c > 'Z'; c = getchar());
        arr[i][1] = c; match = 0;
        for (reg int j = 2; j <= m; ++j) {
            arr[i][j] = getchar();
            for (; match && arr[i][1 + match] != arr[i][j]; match = nxt_col[match]);
            if (match || arr[i][1 + match] == arr[i][j])
                nxt_col[j] = ++match;
            else nxt_col[j] = match = 0;
        }
        tmp = m;
        for (; match; match = nxt_col[match])
            tmp = min(tmp, fac_rows / gcd(max(fac_rows, m - match), min(fac_rows, m - match)) * (m - match));
        fac_rows = max(fac_rows, tmp);
    }

    reg int fac_cols = 0;
    for (reg int j = 1, match; j <= m; ++j) {
        match = 0;
        for (reg int i = 2; i <= n; ++i) {
            for (; match && arr[1 + match][j] != arr[i][j]; match = nxt_row[match]);
            if (match || arr[1 + match][j] == arr[i][j])
                nxt_row[i] = ++match;
            else nxt_row[i] = match = 0;
        }
        if (fac_cols) fac_cols = fac_cols / gcd(max(fac_cols, n - match), min(fac_cols, n - match)) * (n - match);
        else fac_cols = n - match;
        if (fac_cols >= n) {
            fac_cols = n;
            break;
        }
    }

    printf("%d\n", fac_rows * fac_cols);
    
#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}