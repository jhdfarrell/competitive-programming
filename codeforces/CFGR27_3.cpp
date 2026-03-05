#include <iostream>
#include <cstdio>
#include <algorithm>
#include <vector>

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

constexpr int maxn = 200010;

int lg2[maxn], prep[maxn];

int output(int n) {
    int rtn = 0;
    while (lg2[n] == lg2[n - 2]) {
        cout << n << ' ' << n - 1 << ' ';
        n -= 2;
        rtn = rtn & n | n - 1;
    }
    for (int i = 1; i <= n; ++i) {
        cout << prep[i] << ' ';
        if (i & 1) rtn = rtn & prep[i];
        else rtn = rtn | prep[i];
    }
    return rtn;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    int nxt = 0;
    lg2[0] = -1;
    for (int i = 1; i < maxn; ++i) {
        if (i == (1 << nxt))
            lg2[i] = lg2[i - 1] + 1, ++nxt;
        else lg2[i] = lg2[i - 1];
    }

    prep[1] = 2, prep[2] = 4, prep[3] = 5, prep[4] = 1;
    prep[5] = 3, prep[6] = 6, prep[7] = 7, prep[8] = 8;
    for (int i = 16; i < maxn; i <<= 1) {
        for (int j = (i >> 1 | 1); j < i; ++j) {
            prep[j] = (i >> 1 | prep[j - (i >> 1)]);
        }
        prep[i] = i;
    }
    
    // type in your program here
    int T; cin >> T;
    while (T--) {
    // for (int n = 1; n <= 100000; ++n) {
        int n; cin >> n;
        if (n < 8) {
            switch (n) {
            case 5:
                cout << "5\n2 1 3 4 5\n";
                break;
            case 6:
                cout << "7\n1 2 4 6 5 3\n";
                break;
            case 7:
                cout << "7\n2 4 5 1 3 6 7\n";
                break;
            }
        } else if (n & 1) {
            cout << n << '\n';
            int final = output(n - 1) & n;
            cout << n << '\n';
            // if (final != n) while (1);
        } else {
            cout << (1 << lg2[n] + 1) - 1 << '\n';
            int final = output(n);
            cout << '\n';
            // if (final != (1 << lg2[n] + 1) - 1) while (1);
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}