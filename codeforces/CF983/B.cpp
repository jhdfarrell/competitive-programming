#include <iostream>
#include <cstdio>
#include <bits/stdc++.h>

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
        int n, k; cin >> n >> k;
        if (n == 1) {
            cout << "1\n1\n";
        } else if (!(k & 1)) {
            if (k == 1 || k == n) cout << "-1\n";
            else {
                cout << "3\n";
                cout << 1 << ' ' << k << ' ' << k + 1 << '\n';
            }
        } else {
            if (k == 1 || k == n) cout << "-1\n";
            else {
                cout << "3\n";
                cout << 1 << ' ' << k - 1 << ' ' << k + 2 << '\n';
            }
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}