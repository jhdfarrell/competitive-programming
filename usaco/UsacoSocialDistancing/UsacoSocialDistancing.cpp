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

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxm = 100010;

struct Grass {
    ll l, r;
    constexpr bool operator<(const Grass &oth) const {
        return l < oth.l;
    }
}grasses[maxm];

int n, m;

inline void input() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> grasses[i].l >> grasses[i].r;
    sort(grasses + 1, grasses + m + 1);
}

inline bool check(const ll interval) {
    ll cur_grass = 1, lst_pos = -0x3fffffffffffffff;
    for (int i = 1; i <= n; ++i) {
        while (grasses[cur_grass].r - lst_pos < interval && cur_grass <= m)
            ++cur_grass;
        if (cur_grass > m)
            return false;
        lst_pos = max(lst_pos + interval, grasses[cur_grass].l);
    }
    return true;
}
inline void solve() {
    ll lt = 1, rt = grasses[m].r - grasses[1].l, mid;
    while (lt <= rt) {
        mid = lt + rt >> 1;
        if (check(mid))
            lt = mid + 1;
        else rt = mid - 1;
    }
    cout << lt - 1;
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "socdist.in";
    constexpr char *WRITE_FILE_NAME = "socdist.out";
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