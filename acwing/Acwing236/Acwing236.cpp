#include <iostream>
#include <algorithm>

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

int A[1010];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T, n, a;
    cin >> T;
    while (T--) {
        cin >> n;
        int ans = 0, lst = 0;
        for (int i = 1; i <= n; ++i)
            cin >> A[i];
        sort(A + 1, A + n + 1);
        int i = 0;
        while (n--) {
            a = A[++i];
            if (!(n & 1))
                ans ^= a - lst - 1;
            lst = a;
        }
        cout << (ans ? "Georgia" : "Bob") << " will win\n";
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}