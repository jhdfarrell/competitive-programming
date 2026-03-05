#include <iostream>
#include <algorithm>
#include <utility>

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

// #define int ll

constexpr int maxn = 5010;
constexpr int maxm = 100010;
constexpr int M = 1000000007;

using namespace std;

int lines[maxm];
pair<int, int> words[maxn];

int dp[maxn], fixr[maxn];

inline void printarr(int arr[], int n) {
    for (int i = 1; i <= n; ++i)
        cout << arr[i] << ' ';
    cout << '\n';
}
inline void printarr(pair<int, int> arr[], int n) {
    for (int i = 1; i <= n; ++i)
        cout << arr[i].first << ',' << arr[i].second << ' ';
    cout << '\n';
}

inline int fstPow(int a, int k) {
    int rtn = 1;
    while (k) {
        if (k & 1)
            rtn = ((ll)rtn * a) % M;
        a = (ll)a * a % M, k >>= 1;
    }
    return rtn;
}
inline void input(int &n, int &m, int &k) {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> words[i].first >> words[i].second;
    char tmp;
    for (int i = 1; i <= m; ++i) {
        cin >> tmp;
        lines[i] = tmp - 'A' + 1;
    }
}
inline void dpFixLenWays(const int n, const int k) {
    sort(words + 1, words + n + 1);
    
    dp[0] = 1;
    for (int i = 1; i <= k; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i < words[j].first)
                break;
            dp[i] = (dp[i] + dp[i - words[j].first]) % M;
        }
    }
}
inline void findFixRhymeWays(const int n, const int k) {
    for (int i = 1; i <= n; ++i)
        fixr[words[i].second] = (fixr[words[i].second] + dp[k - words[i].first]) % M;
}

inline void compressLines(int &m) {
    sort(lines + 1, lines + m + 1);

    int cnt = 1, lst = 1;
    for (int i = 1; i <= m; ++i) {
        if (lines[i] != lines[lst])
            lines[cnt++] = i - lst, lst = i;
    }
    lines[cnt] = m - lst + 1, m = cnt;
}
inline int calTotWays(const int n, const int m) {
    int ans = 1;
    for (int row = 1; row <= m; ++row) {
        const int base = ans; ans = 0;
        for (int ed = 1; ed <= n; ++ed) {
            const int tms = fstPow(fixr[ed], lines[row]);
            ans = (ans + (ll)base * tms % M) % M;
        }
    }
    return ans;
}

signed main() {
    constexpr char *READ_FILE_NAME = "poetry.in";
    constexpr char *WRITE_FILE_NAME = "poetry.out";

    #ifdef FIO
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef DEBUG
    constexpr bool debug = true;
    #else
    constexpr bool debug = false;
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, m, k;

    input(n, m, k);
    dpFixLenWays(n, k);
    if (debug) printarr(dp, k + 1);
    findFixRhymeWays(n, k);
    if (debug) printarr(fixr, n);
    compressLines(m);
    if(debug) printarr(lines, m);

    cout << calTotWays(n, m);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}