#include <iostream>
#include <algorithm>
#include <string>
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

constexpr int maxn = 3010;

int n;
string s;

int lcp[maxn][maxn];
int suf_diff[maxn][maxn];

inline void getLcp() {
    for (int i = n - 1; ~i; --i)
        for (int j = n - 1; ~j; --j)
            lcp[i][j] = s[i] == s[j] ? lcp[i + 1][j + 1] + 1 : 0;
}

inline bool sLess(const int i, const int j, const int l) {
    return lcp[i][j] < l && s[i + lcp[i][j]] < s[j + lcp[i][j]];
}

int lb[maxn], rb[maxn];
inline void solve() {
    for (int i = 0; i < n; ++i) {
        int lpos = i, rpos = i;
        for (int l = 1, cur = i; i + l <= n; ++l) {
            do --cur; while (~cur && sLess(i, cur, l));
            lb[l] = ++cur;
        }
        for (int l = n - i, cur = i; l; --l) {
            do ++cur; while (cur + l <= n && !sLess(cur, i, l));
            rb[l] = --cur;
            ++suf_diff[l][min(rb[l] - lb[l] + l, n)];
            if(debug) cout << i << ' ' << l << ' ' << lb[l] << ' ' << rb[l] << '\n';
        }
    }
}

int pool[maxn];

int main() {
    #ifdef FIO 
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    cin >> n >> s;
    getLcp();
    solve();
    for (int i = 1; i <= n; ++i)
        for (int j = n; j >= i; --j)
            ++pool[suf_diff[i][j] += suf_diff[i][j + 1]];
    for (int i = 1; i <= n; ++i)
        cout << pool[i] << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}