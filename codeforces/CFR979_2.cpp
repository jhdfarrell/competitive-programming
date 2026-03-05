#include <iostream>
#include <cstdio>
#include <string>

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
    int T, n; cin >> T;
    while (T--) {
        cin >> n;
        if (n == 1)
            cout << "0\n";
        else {
            cout << "01";
            for (int i = 3; i <= n; ++i)
                cout << "0";
            cout << '\n';
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}