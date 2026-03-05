#include <iostream>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
#define FIO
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
constexpr int mlg = 31;

int N, K, arr[maxn], st[mlg][maxn];

inline void initArr() {
    for (int i = 1; i <= N; ++i)
        arr[i] = i;
}
inline void reverseArr(const int l, const int r) {
    for (int fl = l, fr = r; fl < fr; ++fl, --fr)
        swap(arr[fl], arr[fr]);
}

inline void input() {
    int M, l, r;
    cin >> N >> M >> K;
    initArr();
    while (M--) {
        cin >> l >> r;
        reverseArr(l, r);
    }
}

inline void initSt() {
    for (int i = 1; i <= N; ++i)
        st[0][arr[i]] = i;
    for (int k = 1; k < mlg; ++k)
        for (int i = 1; i <= N; ++i)
            st[k][i] = st[k - 1][st[k - 1][i]];
}
inline int query(int x, const int t) {
    if (!t) return x;
    int cur = 0;
    for (int k = mlg - 1; ~k; --k)
        if (cur + (1 << k) < t)
            x = st[k][x], cur += (1 << k);
    return st[0][x];
}

inline void solve() {
    for (int i = 1; i <= N; ++i)
        arr[query(i, K)] = i;
    for (int i = 1; i <= N; ++i)
        cout << arr[i] << '\n';
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "swap.in";
    constexpr char *WRITE_FILE_NAME = "swap.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input(); initSt(); solve();

    #ifndef TEST
    // while (true);
    main();
    #endif

    return 0;
}