#include <iostream>
#include <cstdio>
#include <iomanip>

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
// #define double long double

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 1010;

int n, m, x, y;
double dp[maxn];

double alpha[maxn][maxn];

void eliminate(const int row, const int srow) {
    const double ratio = alpha[srow][row] / alpha[srow][srow];
    if (srow != m)
        alpha[srow + 1][row] -= alpha[srow + 1][srow] * ratio;
    alpha[m + 1][row] -= alpha[m + 1][srow] * ratio;
    alpha[srow][row] = 0.0;
}
void gaussianEliminate() {
    for (int c = 1; c < m; ++c)
        eliminate(c + 1, c);
    for (int c = m; c > 1; --c)
        eliminate(c - 1, c);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> m >> x >> y;
    if (m == 1) {
        double ans = 0.0;
        for (int i = n; i > x; --i) {
            ans = (1.0 + ans * 0.5) * 2.0;
        }
        cout << fixed << setprecision(4) << ans;
    } else {
        for (int c = 1; c <= m; ++c)
            dp[c] = 0.0;
        for (int r = n - 1; r >= x; --r) {
            alpha[1][1] = 2.0 / 3.0, alpha[2][1] = -1.0 / 3.0, alpha[m + 1][1] = 1.0 + dp[1] / 3.0;
            alpha[m][m] = 2.0 / 3.0, alpha[m - 1][m] = -1.0 / 3.0, alpha[m + 1][m] = 1.0 + dp[m] / 3.0;
            for (int c = 2; c < m; ++c) {
                alpha[c - 1][c] = -1.0 / 4.0;
                alpha[c][c] = 3.0 / 4.0;
                alpha[c + 1][c] = -1.0 / 4.0;
                alpha[m + 1][c] = 1.0 + dp[c] / 4.0;
            }
            gaussianEliminate();
            dp[1] = alpha[m + 1][1] / alpha[1][1];
            dp[m] = alpha[m + 1][m] / alpha[m][m];
            for (int c = 2; c < m; ++c)
                dp[c] = alpha[m + 1][c] / alpha[c][c];
        }
        cout << fixed << setprecision(4) << dp[y];
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}