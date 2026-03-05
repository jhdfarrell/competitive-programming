#include <iostream>
#include <cstdio>
#include <algorithm>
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

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        if (n < 4 && n != 2) {
            cout << -1 << '\n';
            continue;
        }
        if (n & 1) {
            for (int i = 1; i + 4 <= n; ++i)
                cout << 3;
            cout << 6366 << '\n';
        } else {
            for (int i = 1; i + 2 <= n; ++i)
                cout << 3;
            cout << 66 << '\n';
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}