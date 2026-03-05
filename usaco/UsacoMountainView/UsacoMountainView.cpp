#include <iostream>
#include <algorithm>
#include <unordered_map>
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

struct Mountain {
    int l, r;
    constexpr bool operator<(const Mountain &oth) const {
        return l < oth.l;
    }
}mounts[maxn];

int n;

inline void input() {
    cin >> n;
    for (int i = 1, x, y; i <= n; ++i) {
        cin >> x >> y;
        mounts[i] = { x - y, x + y };
    }
    sort(mounts + 1, mounts + n + 1);
}

unordered_map<int, bool> visl, visr;
inline void solve() {
    int ans = n, r = 0;
    for (int i = 1; i <= n; ++i) {
        if (visl[mounts[i].l] || visr[mounts[i].r] || mounts[i].r < r)
            --ans;
        visl[mounts[i].l] = visr[mounts[i].r] = true, r = max(r, mounts[i].r);
    }
    cout << ans;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "mountains.in";
    constexpr char *WRITE_FILE_NAME = "mountains.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    solve();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}