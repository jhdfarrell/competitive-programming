#include <cstdio>
#include <algorithm>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 500, ext = 10;

int fa[maxn * 3 + ext];

void init(const int n) {
    for (int i = 1; i <= n; ++i)
        fa[i] = i;
}
int find(const int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
void merge(const int a, const int b) {
    fa[find(a)] = find(b);
}

char rel[maxn * 4 + ext];
int n, m, A[maxn * 4 + ext], B[maxn * 4 + ext];

void inputLine(int &a, int &b, char &rel) {
    a = 0, b = 0;
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    while (c >= '0' && c <= '9')
        a = (a << 3) + (a << 1) + c - '0', c = getchar();
    rel = c, c = getchar();
    while (c >= '0' && c <= '9')
        b = (b << 3) + (b << 1) + c - '0', c = getchar();
}

int main() {
    // type in your program here
    while (scanf("%d%d", &n, &m) != EOF) {
        for (int i = 1; i <= m; ++i)
            inputLine(A[i], B[i], rel[i]), ++A[i], ++B[i];
        int cnt = 0, judge, mx = 0;
        for (int i = 1; i <= n; ++i) {
            init(n * 3);
            bool flag = false;
            for (int j = 1; j <= m; ++j) {
                bool error;
                if (A[j] == i || B[j] == i)
                    continue;
                if (rel[j] == '<')
                    error = (find(A[j]) == find(B[j]) || find(A[j] + n) == find(B[j]));
                else if (rel[j] == '>')
                    error = (find(A[j]) == find(B[j]) || find(A[j]) == find(B[j] + n));
                else error = (find(A[j]) == find(B[j] + n) || find(A[j] + n) == find(B[j]));
                if (error) {
                    mx = max(j, mx);
                    flag = true;
                    break;
                }
                if (rel[j] == '<')
                    merge(A[j], B[j] + n), merge(A[j] + n, B[j] + n + n), merge(A[j] + n + n, B[j]);
                else if (rel[j] == '>')
                    merge(A[j] + n, B[j]), merge(A[j] + n + n, B[j] + n), merge(A[j], B[j] + n + n);
                else merge(A[j], B[j]), merge(A[j] + n, B[j] + n), merge(A[j] + n + n, B[j] + n + n);
            }
            if (!flag)
                ++cnt, judge = i;
            if (cnt > 1)
                break;
        }
        if (cnt > 1)
            puts("Can not determine");
        else if (cnt == 1)
            printf("Player %d can be determined to be the judge after %d lines\n", judge - 1, mx);
        else puts("Impossible");
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}