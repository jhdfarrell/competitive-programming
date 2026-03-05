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
    cin >> T;
    ll a, b;
    constexpr ll m1 = 400000000LL, m2 = m1 - 1;
    while (T--) {
        cout << "? " << m1 << endl; cin >> a;
        if (a == -1) return 0;
        cout << "? " << m2 << endl; cin >> b;
        if (b == -1) return 0;
        
        const ll x = (b - a + m2) % m2;

        cout << "! " << m1 * x + a << endl;
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}