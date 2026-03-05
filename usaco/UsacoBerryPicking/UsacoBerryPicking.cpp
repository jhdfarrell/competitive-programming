#include <iostream>
#include <algorithm>
#include <queue>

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

constexpr int maxn = 1010;
constexpr int maxb = 1000;

int n, k, berries[maxn];

inline void input() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> berries[i];
    sort(berries + 1, berries + n + 1, greater<int>());
}

inline int divide(const int div) {
    int n_elsie_berry = 0;
    priority_queue<int> bessie_berries;
    for (int i = 1; i <= n; ++i)
        n_elsie_berry += berries[i] / div,
        bessie_berries.push(berries[i] % div);
    
    if (n_elsie_berry < k >> 1)
        return -1;
    n_elsie_berry -= k >> 1;
    
    int sum_bessie_berries = div * min(n_elsie_berry, k >> 1);
    for (int i = n_elsie_berry; i < k >> 1; ++i)
        sum_bessie_berries += bessie_berries.top(),
        bessie_berries.pop();
    
    return sum_bessie_berries;
}

inline int solve() {
    int ans = 0;
    for (int div = 1; div <= maxb; ++div)
        ans = max(ans, divide(div));
    return ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "berries.in";
    constexpr char *WRITE_FILE_NAME = "berries.out";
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
    while (true);
    #endif

    return 0;
}