#include <iostream>
#include <cstdio>
#include <algorithm>
#include <vector>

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
    int T; cin >> T;
    while (T--) {
        int n, m, r, c;
        cin >> n >> m >> r >> c;
        cout << ll(n - r) * (m - 1) + ll(n - r) * (m) + ll(m - c) << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}