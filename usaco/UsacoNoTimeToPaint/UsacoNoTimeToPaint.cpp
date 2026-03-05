#include <iostream>
#include <algorithm>
#include <cstring>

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

constexpr int maxn = 100010;
constexpr int mlg = 15;

inline int log2(int x) {
    int rtn = 0;
    while (x != 1)
        x >>= 1, ++rtn;
    return rtn;
}

char col[maxn];
int n, q, ql[maxn], qr[maxn], dp[2][maxn];

class StSheet {
private:
    char st[mlg][maxn];
public:
    inline void init() {
        for (int i = 1; i <= n; ++i)
            st[0][i] = col[i];
        for (int k = 1; k < mlg; ++k)
            for (int i = 1; i <= n; ++i)
                st[k][i] = min(st[k - 1][i], st[k - 1][min(i + (1 << k - 1), n)]);
    }
    inline char queryMin(int a, int b) {
        if (b < a) swap(a, b);
        const int k = log2(b - a + 1);
        return min(st[k][a], st[k][a + b - a - (1 << k) + 1]);
    }
}st;

inline void input() {
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> col[i];
    for (int i = 1; i <= q; ++i)
        cin >> ql[i] >> qr[i];
}

int lst[1 << 7];
inline void dynamicProgramming(const int it_st, const int it_ed, const int it_d, const int type) {
    memset(lst, 0, sizeof(lst));
    for (int i = it_st; i != it_ed; i += it_d) {
        dp[type][i] = (col[i] == col[i - it_d]
            ? dp[type][i - it_d]
            : dp[type][i - it_d] + (col[i] > st.queryMin(lst[col[i]] + it_d, i - it_d) || !lst[col[i]]));
            lst[col[i]] = i;
    }
}

inline void answerQueries() {
    for (int i = 1; i <= q; ++i)
        cout << dp[0][ql[i] - 1] + dp[1][qr[i] + 1] << '\n';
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
    input(); st.init();
    dynamicProgramming(1, n + 1, 1, 0);
    dynamicProgramming(n, 0, -1, 1);
    answerQueries();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}