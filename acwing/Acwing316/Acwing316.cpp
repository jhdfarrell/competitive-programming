#include <iostream>
#include <cstdio>
#include <vector>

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

constexpr int maxn = 110, maxa = 20110, inf = 10000, offset = 10005;

int n, t, arr[maxn];
int dp[maxn][maxa];

void calcDp() {
    cin >> n >> t >> arr[1] >> arr[2];
    dp[1][arr[1] + offset] = 1, dp[2][arr[1] - arr[2] + offset] = arr[1] + offset;
    for (int i = 3; i <= n; ++i) {
        cin >> arr[i];
        for (int j = -inf; j <= inf; ++j) {
            if (dp[i - 1][j - arr[i] + offset])
                dp[i][j + offset] = j - arr[i] + offset;
            else if (dp[i - 1][j + arr[i] + offset])
                dp[i][j + offset] = j + arr[i] + offset;
            else dp[i][j + offset] = 0;
        }
    }
}

bool op[maxn];
void getOps() {
    for (int i = n, cur = t + offset; i > 1; --i)
        op[i] = (dp[i][cur] - arr[i] == cur), cur = dp[i][cur];
    op[1] = 0;
}

void output() {
    for (int i = n; i > 1; --i) {
        if (op[i] == op[i - 1]) {
            int j = i;
            while (op[j] == op[j - 1])
                --j;
            --j;
            while (i != j)
                cout << j << '\n', --i;
            ++i;
        } else cout << i - 1 << '\n';
    }
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    calcDp();
    getOps();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}