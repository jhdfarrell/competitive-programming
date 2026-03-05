#include <iostream>
#include <cstdio>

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

constexpr int maxn = 105, inf = 0x3fffffff;

int dp[maxn][maxn], lst[maxn][maxn];

constexpr int max(const int a, const int b) { return a > b ? a : b; }

void outSteps(const int n_bouq, const int chose) {
    if (!n_bouq) return;
    outSteps(n_bouq - 1, lst[n_bouq][chose]);
    cout << chose << ' ';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; ++i)
        dp[0][i] = -inf;
    for (int i = 1, inp; i <= n; ++i) {
        int mx = dp[i - 1][0], mx_ind = 0;
        dp[i][0] = -inf;
        for (int j = 1; j <= m; ++j) {
            cin >> inp;
            dp[i][j] = mx + inp, lst[i][j] = mx_ind;
            if (dp[i - 1][j] > mx)
                mx = dp[i - 1][j], mx_ind = j;
        }
    }

    int mx = -inf, mx_ind = 0;
    for (int i = 1; i <= m; ++i)
        if (dp[n][i] > mx)
            mx = dp[n][i], mx_ind = i;
    cout << mx << '\n';
    outSteps(n, mx_ind);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}