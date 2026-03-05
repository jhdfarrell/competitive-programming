#include <cstdio>
#include <algorithm>

using namespace std;

typedef long long LL;

const int maxn = 3007;

int n, k, lg2k, st[maxn][maxn][2];

template <typename T>
inline T flrLog2(T n) {
    T base = 1, rtn = 0;
    while (base<<1 <= n)
        base <<= 1,
        rtn++;
    return rtn;
}

template <typename T>
inline int max(T a, T b, T c) {
    return max(max(a, b), c);
}

template <typename T>
inline int max(T a, T b, T c, T d) {
    return max(max(a, b), max(c, d));
}

inline void initSt() {
    for (int d = 1; d <= lg2k; d++) {
        for (int i = 1 + (1 << d) - 1; i <= n; i++) {
            for (int j = 1; j + (1 << d) - 1 <= i; j++) {
                if (d == 1) {
                    st[i][j][d & 1] = max(
                        st[i][j][~d & 1],
                        max(st[i - (1 << (d - 1))][j][~d & 1], st[i][j + (1 << (d - 1))][~d & 1])
                    );
                } else {
                    st[i][j][d & 1] = max(
                        st[i][j][~d & 1],
                        max(st[i - (1 << (d - 1))][j][~d & 1], st[i][j + (1 << (d - 1))][~d & 1]),
                        st[i - (1 << (d - 2))][j + (1 << (d - 2))][~d & 1],
                        max(st[i - (1 << (d - 2))][j][~d & 1], st[i][j + (1 << (d - 2))][~d & 1])
                    );
                }
            }
        }
    }
}

int main() {
    scanf("%d%d", &n, &k);
    lg2k = flrLog2(k);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            scanf("%d", &st[i][j][0]);
        }
    }

    initSt();

    LL ans = 0;
    for (int i = 1 + k - 1; i <= n; i++) {
        for (int j = 1; j + k - 1 <= i; j++) {
            // LL tmp = ans;
            ans += max(
                st[i][j][lg2k & 1],
                max(st[i][j + k - (1 << lg2k)][lg2k & 1], st[i - k + (1 << lg2k)][j][lg2k & 1]),
                max(st[i][j + j + k - (1 << lg2k) >> 1][lg2k & 1], st[i + i - k + (1 << lg2k) >> 1][j][lg2k & 1]),
                st[i + i - k + (1 << lg2k) >> 1][j + j + k - (1 << lg2k) >> 1][lg2k & 1]
            );
            // printf("%d %d: %lld\n", i, j, ans - tmp);
        }
    }

    printf("%lld", ans);

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}