#include <iostream>
#include <algorithm>
#include <unordered_map>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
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
    #ifdef FIO
    constexpr char *READ_FILE_NAME = ".in";
    constexpr char *WRITE_FILE_NAME = ".out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T, n, arr[7];
    cin >> T;
    while (T--) {
        cin >> n;
        for (int i = 0; i < n; ++i)
            cin >> arr[i];

        sort(arr, arr + n);
        unordered_map<int, bool> poss;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; arr[j] < arr[i]; ++j)
                poss[arr[i] - arr[j]] = true;
            poss[arr[i]] = true;
        };

        int ans = 0;
        for (auto A : poss)
            for (auto B : poss)
                for (auto C : poss)
                    #define a A.first
                    #define b B.first
                    #define c C.first
                    if (a <= b && b <= c) {
                        unordered_map<int, int> ex;
                        ++ex[a], ++ex[b], ++ex[c], ++ex[a + b], ++ex[a + c], ++ex[b + c], ++ex[a + b + c];
                        int cnt = 0;
                        for (int i = 0; i < n; ++i)
                            cnt += (ex[arr[i]]-- > 0);
                        if (cnt == n)
                            ++ans;
                    }
        cout << ans << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}