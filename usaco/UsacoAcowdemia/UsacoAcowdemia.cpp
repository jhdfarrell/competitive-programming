#include <iostream>
#include <set>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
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

constexpr int maxn = 100010;

int n, k, l, cit[maxn];

inline void input() {
    cin >> n >> k >> l;
    for (int i = 1; i <= n; ++i)
        cin >> cit[i];
}

inline void init() {
    sort(cit + 1, cit + n + 1, greater<int>());
}

inline bool check(const int h) {
    ll sum = 0;
    for (int i = 1; i <= h; ++i) {
        if (cit[i] >= h) continue;
        if (h - cit[i] > k)
            return false;
        sum += h - cit[i];
    }
    return sum <= k * (ll)l;
}

inline void dichotomy() {
    int lt = 1, rt = n, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        if (check(mid))
            lt = mid + 1;
        else rt = mid - 1;
    }
    
    cout << lt - 1 << '\n';
}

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
    input();
    init();
    dichotomy();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}