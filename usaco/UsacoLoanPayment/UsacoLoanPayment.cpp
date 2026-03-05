#include <iostream>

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

constexpr ll maxn = 1000000000000;

ll n, k, m;

inline void input() {
    cin >> n >> k >> m;
}

constexpr ll div_line = 1000000;
inline bool check(const ll x) {
    ll g = 0;
    ll day = 0;
    for (ll gv = n / x; day < k && g < n && gv > m; gv = (n - g) / x) {
        const ll up_nmg = n - g, low_nmg = gv * x;
        g += min((up_nmg - low_nmg) / gv + 1, k - day) * max(gv, m);
        day += min((up_nmg - low_nmg) / gv + 1, k - day);
    }
    g += (k - day) * m;
    return g >= n;
}

inline ll solve() {
    ll lt = 1, rt = maxn, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        if (check(mid))
            lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "loan.in";
    constexpr char *WRITE_FILE_NAME = "loan.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    cout << solve();

    #ifndef TEST
    main();
    #endif

    return 0;
}