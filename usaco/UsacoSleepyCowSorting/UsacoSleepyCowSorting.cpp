#include <iostream>
#include <algorithm>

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

int n, pos[maxn];

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> pos[i];
    sort(pos + 1, pos + n + 1);
}

inline int count(const int st, const int r) {
    int rtn = 0, i;
    for (i = st; pos[i] <= r && i <= n; ++i)
        ++rtn;
    if (pos[i - 1] == r - 1 && rtn == n - 1)
        return rtn - 1;
    return rtn;
}

inline int solve1() {
    int ans = n;
    for (int l = 1; l <= n; ++l) {
        const int cnt = count(l, pos[l] + n - 1);
        ans = min(ans, n - cnt);
    }
    return ans;
}

inline int solve2() {
    return (pos[n] - pos[1] + 1) + (-n + 1) + (-min(pos[2] - pos[1], pos[n] - pos[n - 1]));
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "herding.in";
    constexpr char *WRITE_FILE_NAME = "herding.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    const int ans1 = solve1();
    const int ans2 = solve2();
    cout << ans1 << '\n' << ans2;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}