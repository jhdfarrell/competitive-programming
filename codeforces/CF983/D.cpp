#include <iostream>
#include <bits/stdc++.h>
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
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        if (n == -1) return 0;
        vector<int> ans;
        for (int i = 1, p = 0; i < n; ++i) {
            if (i == n - 1 && p == 0) {
                ans.push_back(1);
                continue;
            }
            while (p < i - 1) {
                cout << "? " << (p ? p : 1) << ' ' << i << endl;
                int r; cin >> r;
                if (r == -1) return 0;
                if (r == (p ? 0 : 1)) break;
                if (++p == 1) break;
            }
            ans.push_back(p);
            if (p) ++p;
        }
        cout << "! ";
        for (int i = 0; i < n - 1; ++i)
            cout << ans[i] << ' ';
        cout << endl;
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}