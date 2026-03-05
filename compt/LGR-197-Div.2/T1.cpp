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

ll n, m, x, y;
int k;

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> m;
    cin >> k;
    int ans = k;
    for (int i = 1; i <= k; ++i) {
        cin >> x >> y;
        if (x - y > 0LL)
            --ans;
    }
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}