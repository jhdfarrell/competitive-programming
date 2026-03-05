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
typedef long double ld;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200010;

int n, a[maxn];

ld arg[maxn][6];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        for (int i = 1; i <= n; ++i) {
            arg[i][0] = 1, arg[i][1] = 2, arg[i][2] = 1, arg[i][3] = 0;
            arg[i][0] += 0, arg[i][1] += -1, arg[i][2] += -2, arg[i][3] += -1;
            arg[i][4] = a[i + 1] - a[i];
            if (i == n) arg[i][4] = a[1] - a[n];
        }
        for (int i = 1; i <= n; ++i) {
            for (int j = i - 1; j >= i - 4 && j; --j) {
                const int diff = i - j;
                const ld tms = arg[j][diff] / arg[i][0];
                for (int k = diff; k < 4; ++k)
                    arg[j][k] -= arg[i][k - diff] * tms;
                arg[j][4] -= arg[i][4] * tms;
            }
        }
        for (int i = 1; i <= n; ++i) {
            
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}