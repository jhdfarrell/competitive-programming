#include <cstdio>
#include <cstring>

#ifdef ONLINE_JUDGE
#define TEST
#else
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

constexpr int maxn = 100000, maxc = 18, ext = 10, inf = 0x3f3f3f3f;

int dp[(1 << maxc) + ext];
int C, N, ln[maxn + ext];

constexpr int min(const int a, const int b) {
    return a < b ? a : b;
}

void init() {
    memset(dp, 0x3f, sizeof(dp));
}

void input() {
    char c;
    scanf("%d%d", &C, &N);
    for (int i = 1; i <= N; ++i) {
        getchar();
        for (int j = 1; j <= C; ++j) {
            c = getchar();
            ln[i] = ln[i] << 1 | (c == 'H');
        }
        dp[ln[i]] = 0;
    }
}

void calcDp() {
    const int pow_c = 1 << C;
    for (int k = 1; k <= C; ++k) {
        for (int state = 0; state < pow_c; ++state) {
            dp[state ^ (1 << k - 1)] = min(dp[state] + 1, dp[state ^ (1 << k - 1)]);
        }
    }
    #ifdef DEBUG
    for (int state = 0; state < pow_c; ++state) {
        for (int i = pow_c >> 1; i; i >>= 1) {
            if (state & i)
                putchar('H');
            else putchar('G');
        }
        printf("%d\n", dp[state]);
    }
    #endif
}

void output() {
    const int lm = (1 << C) - 1;
    for (int i = 1; i <= N; ++i) {
        printf("%d\n", C - dp[~ln[i] & lm]);
    }
}

int main() {
    // type in your program here
    init(); input(); calcDp(); output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}