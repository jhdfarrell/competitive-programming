#include <iostream>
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

constexpr int maxn = 2010;

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T, n, m, k;
    cin >> T;
    while (T--) {
        cin >> n >> m >> k;
        const int mn = min(n, m);
        for (int i = 1; i <= mn; ++i) {
            for (int j = 1; j < i; ++j) {
                if (k > mn - i + 1) cout << 'S', --k;
                else cout << '.';
            }
            if (k) cout << 'S', --k;
            else cout << '.';
            for (int j = i + 1; j <= m; ++j) {
                if (k > mn - i) cout << 'S', --k;
                else cout << '.';
            }
            cout << '\n';
        }
        for (int i = mn + 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j)
                if (k) cout << 'S', --k;
                else cout << '.';
            cout << '\n';
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}