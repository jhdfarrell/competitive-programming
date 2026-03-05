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

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T;
    ll x1, x2, y1, y2;
    cin >> T;
    ll inf = 1000000000000000000;
    while (T--) {
        x1 = inf; cout << "? " << x1 << endl; cin >> y1;
        x2 = x1 - y1 - 1; cout << "? " << x2 << endl; cin >> y2;
        cout << "! " << y2 + 1 << endl;
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}