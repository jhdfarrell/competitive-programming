#include <iostream>
#include <cstdio>
#include <vector>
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

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T, n; cin >> T;
    string bins;
    while (T--) {
        cin >> n >> bins;
        bool ans = (bins[0] == '1' || bins[n - 1] == '1');
        for (int i = 1; i < n && !ans; ++i)
            ans = (bins[i] == '1' && bins[i - 1] == '1');
        cout << (ans ? "YES\n" : "NO\n");
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}