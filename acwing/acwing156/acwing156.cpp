#include <cstdio>
#include <algorithm>
#define reg register

typedef long long ll;

using namespace std;

constexpr int maxn = 1010;
constexpr int P1 = 3;
constexpr int M = 9999997;
constexpr int P2 = 131;
constexpr int A = 1 << 25;

bool vis1[M], vis2[A];
int arr[maxn][maxn];
int pows1[maxn], pows2[maxn];

inline int get() {
    reg char c;
    for (c = getchar(); c != '0' && c != '1'; c = getchar());
    return c - 47;
}

int main() {
    reg int n, m, a, b;
    reg ll tmp;

    scanf("%d%d%d%d", &n, &m, &a, &b);
    pows1[0] = pows2[0] = 1;
    for (reg int i = 0, st = a * (b - 1); i < st; ++i) {
        pows1[0] = (ll)pows1[0] * P1 % M;
        pows2[0] = (ll)pows2[0] * P2 % A;
    }
    for (reg int i = 1; i < a; ++i) {
        pows1[i] = (ll)pows1[i - 1] * P1 % M;
        pows2[i] = (ll)pows2[i - 1] * P2 % A;
    }
    for (reg int i = 1; i <= n; ++i)
        for (reg int j = 1; j <= m; ++j)
            arr[i][j] = get();
    
    for (reg int i = a, hs1, hs2, j, k, st, fx; i <= n; ++i) {
        hs1 = hs2 = 0;
        for (j = 1; j <= b; ++j) {
            for (k = i - a + 1; k <= i; ++k) {
                hs1 = ((ll)hs1 * P1 + arr[k][j]) % M;
                hs2 = ((ll)hs2 * P2 + arr[k][j]) % A;
            }
        }
        vis1[hs1] = vis2[hs2] = 1;
        #ifdef DEBUG
        printf("hs:%d %d %d\n", i, b, hs);
        #endif
        for (; j <= m; ++j) {
            for (k = i - a + 1, st = a - 1, fx = j - b; k <= i; ++k, --st) {
                hs1 = (hs1 - (arr[k][fx] - 1 ? (pows1[st] << 1) : (pows1[st]))) % M;
                hs2 = (hs2 - (arr[k][fx] - 1 ? (pows2[st] << 1) : (pows2[st]))) % A;
                if (hs1 < 0)
                    hs1 += M;
                if (hs2 < 0)
                    hs2 += A;
            }
            for (k = i - a + 1; k <= i; ++k) {
                hs1 = ((ll)hs1 * P1 + arr[k][j]) % M;
                hs2 = ((ll)hs2 * P2 + arr[k][j]) % A;
            }
            vis1[hs1] = vis2[hs2] = 1;
            #ifdef DEBUG
            printf("hs:%d %d %d\n", i, j, hs);
            #endif
        }
    }

    reg int q, hs1, hs2;
    scanf("%d", &q);
    for (; q--; ) {
        hs1 = hs2 = 0;
        for (reg int i = 1; i <= a; ++i)
            for (reg int j = 1; j <= b; ++j)
                arr[i][j] = get();
        for (reg int j = 1; j <= b; ++j) {
            for (reg int i = 1; i <= a; ++i) {
                hs1 = ((ll)hs1 * P1 + arr[i][j]) % M;
                hs2 = ((ll)hs2 * P2 + arr[i][j]) % A;
            }
        }
        #ifdef DEBUG
        printf("hs:%d\n", hs);
        #endif
        printf("%d\n", vis1[hs1] && vis2[hs2]);
    }

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}