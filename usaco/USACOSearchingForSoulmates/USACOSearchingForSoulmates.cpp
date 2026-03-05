#include <iostream>
#include <algorithm>
#include <cmath>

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

int cnt;
ll b_path[128 + 5];

ll f(ll a, const ll b) {
    if (a > b) return (a & 1) + f(a + 1 >> 1, b) + 1;
    const int x = lower_bound(b_path + 1, b_path + cnt + 1, a) - b_path;
    return b_path[x] - a > 5 ? (a & 1) + f(a + 1 >> 1, b) + 1 : b_path[x] - a + cnt - x;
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
    int n;
    ll a, b, c;
    cin >> n;
    while (n--) {
        cin >> a >> b;
        
        cnt = 0, c = b;
        while (c) b_path[++cnt] = c, c & 1 ? --c : c >>= 1;
        
        for (int i = 1; i << 1 <= cnt; ++i)
            swap(b_path[i], b_path[cnt - i + 1]);
        
        cout << f(a, b) << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}