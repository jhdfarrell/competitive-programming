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
        int n, cnt0 = 0, cnt1 = 0; cin >> n;
        for (int i = 1, a; i <= (n << 1); ++i) {
            cin >> a;
            if (a) ++cnt1;
            else ++cnt0;
        }
        if (cnt1 & 1) cout << 1 << ' ';
        else cout << 0 << ' ';
        cout << min(cnt1, cnt0) << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}