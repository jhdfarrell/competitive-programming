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

constexpr int maxn = 100010;

int n, m, p[maxn];

struct WormHole {
    int a, b, w;
    inline void input() {
        cin >> a >> b >> w;
    }
}wormholes[maxn];

struct UnionSet {
    int fa[maxn];
    inline void init() {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    
    int find(const int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    inline void merge(const int a, const int b) {
        fa[find(a)] = find(b);
    }
}union_set;

inline void input() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= m; ++i)
        wormholes[i].input();
}

inline bool check(const int lowest_w) {
    union_set.init();
    for (int i = 1; i <= m; ++i)
        if (wormholes[i].w >= lowest_w)
            union_set.merge(wormholes[i].a, wormholes[i].b);
    for (int i = 1; i <= n; ++i)
        if (union_set.find(p[i]) != union_set.find(i))
            return false;
    return true;
}

inline int solve() {
    int lt = 1, rt = 1000000001, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        if (check(mid))
            lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1 <= 1000000000 ? lt - 1 : -1;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "wormsort.in";
    constexpr char *WRITE_FILE_NAME = "wormsort.out";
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