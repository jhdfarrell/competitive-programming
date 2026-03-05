#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
#include <string>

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

constexpr int maxn = 2000010;

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int C, T, n, m; cin >> C >> T;
    while (T--) {
        cin >> n >> m;
        string up, bu;
        cin >> up >> bu;
        up = " " + up, bu = " " + bu;
        vector<vector<int>> dp_leq(n + 1, vector<int>(2)), dp_geq(n + 1, vector<int>(2));
        int mx_leq = 0, mx_geq = 0;
        for (int i = 1; i <= n; ++i) {
            if (up[i] + bu[i] == '0' + '2')
                dp_leq[i][0] = dp_leq[i][1] = max(max(dp_leq[i - 1][0], dp_leq[i - 1][1]), 0) + 2,
                dp_geq[i][0] = dp_geq[i][1] = max(max(dp_geq[i - 1][0], dp_geq[i - 1][1]), 0) + 2;
            else if (up[i] + bu[i] == '0' + '0')
                dp_leq[i][0] = max(dp_leq[i - 1][0], 0) - 1, dp_leq[i][1] = max(dp_leq[i - 1][1], 0) - 1,
                dp_geq[i][0] = max(dp_geq[i - 1][0], 0) - 1, dp_geq[i][1] = max(dp_geq[i - 1][1], 0) - 1;
            else if (up[i] == '1')
                dp_leq[i][0] = dp_leq[i][1] = max(max(dp_leq[i - 1][0], dp_leq[i - 1][1]), 0),
                dp_geq[i][0] = max(dp_geq[i - 1][0], 0) + 1, dp_geq[i][1] = max(max(dp_geq[i - 1][0], dp_geq[i - 1][1]), 0);
            else if (bu[i] == '1')
                dp_leq[i][0] = dp_leq[i][1] = max(max(dp_leq[i - 1][0], dp_leq[i - 1][1]), 0),
                dp_geq[i][0] = max(max(dp_geq[i - 1][0], dp_geq[i - 1][1]), 0), dp_geq[i][1] = max(dp_geq[i - 1][1], 0) + 1;
            mx_leq = max(max(dp_leq[i][0], dp_leq[i][1]), mx_leq);
            mx_geq = max(max(dp_geq[i][0], dp_geq[i][1]), mx_geq);
        }
        cout << max(mx_leq, mx_geq - (m << 1)) << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}