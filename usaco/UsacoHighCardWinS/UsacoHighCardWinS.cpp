#include <iostream>
#include <set>
#include <algorithm>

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

constexpr int maxn = 50010;

int n, a[maxn];
set<int> st;

inline void input() {
    cin >> n;
    for (int i = 1; i <= (n << 1); ++i)
        st.insert(i);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        st.erase(a[i]);
    }
}

inline int solve() {
    int rtn = 0;
    for (int i = 1; i <= n; ++i) {
        const auto d = st.lower_bound(a[i]);
        if (d != st.end()) ++rtn, st.erase(d);
    }
    return rtn;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "highcard.in";
    constexpr char *WRITE_FILE_NAME = "highcard.out";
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