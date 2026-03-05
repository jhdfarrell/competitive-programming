#include <iostream>
#include <cstdio>
#include <algorithm>

#ifndef ONLINE_JUDGE
#define ONLINE_JUDGE
#endif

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
    int T, n, mn, mx; cin >> T;
    while (T--) {
        cin >> n;
        mn = 1000, mx = 0;
        for (int i = 1, a; i <= n; ++i)
            cin >> a, mn = min(a, mn), mx = max(a, mx);
        cout << (mx - mn) * (n - 1) << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}