#include <iostream>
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

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif
// #define int ll
typedef long long ll;
constexpr int maxn = 7501;

int fa[maxn];

int find(const int x) {
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}

inline void merge(const int x, const int y) {
    fa[find(x)] = fa[find(y)];
}

int calc(const ll x, const ll y) {
    return ((-84 * x - 48 * y) % 2019201997LL + 2019201997LL) % 2019201997LL;
}

bool cmp(const pair<int, int> i, const pair<int, int> j) {
    return calc(i.first, i.second) < calc(j.first, j.second);
}

pair<int ,int > st[maxn * maxn];

signed main() {
    // cout << calc(1, 3);
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "walk.in";
    constexpr char *WRITE_FILE_NAME = "walk.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n, k;

    cin >> n >> k;

    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (i != j) st[++cnt] = make_pair(i, j);
    sort(st + 1, st + cnt + 1, cmp);
    // for (int i = 1; i <= n - k; ++i)
        // if (st[i].first < n - k - 1 || st[i].second < n - k - 1)return 0;

    for (int i = 1; i <= n; ++i)
        fa[i] = i;

    int c = 1, tm;
    for (tm = 1; n > k; ++tm) {
        // cout << st[tm].first << ' ' << st[tm].second << ' '<<find(st[tm].first)<<' '<<find(st[tm].second) << ' '<<calc(st[tm].first,st[tm].second) << '\n';
        if (find(st[tm].first) == find(st[tm].second)) {
        } else {
            merge(st[tm].first, st[tm].second);
            // cout << "merge: " << st[tm].first << ' ' << st[tm].second << '\n';
            --n;
        }
    }
    // int ccc = 0;
    // for (int i = 1; i <= 10; ++i)
        // cout << fa[i] << ' ';cout << '\n';
    // cout << st[tm].first << ' ' << st[tm].second<<'\n';
    // if (st[tm].first != k - 1)cout << st[k - n].first;
    // cout << calc(k - 1, n);cout << '\n';
    // return 0;
    while (find(st[tm].first) == find(st[tm].second))++tm;cout << calc(st[tm].first, st[tm].second);

    #ifndef TEST
    while (true);
    #endif

    return 0;
}