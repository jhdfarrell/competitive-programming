#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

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
constexpr int maxsqn = 1000010;

struct Cow {
    string dir;
    int x, y;
}cows[maxn];

struct Inter {
    int cow_n, cow_e, x, y, t, type;
    constexpr bool operator<(const Inter &oth) const {
        return t < oth.t;
    }
}inters[maxsqn];

int n, n_inter, fa[maxn];
vector<int> sons[maxn];

inline void input() {
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> cows[i].dir >> cows[i].x >> cows[i].y;
}

inline void findInters() {
    for (int i = 1; i <= n; ++i)
        for (int j = 1; cows[i].dir == "N" && j <= n; ++j)
            if (cows[j].dir == "E")
                if (cows[i].y <= cows[j].y && cows[j].x <= cows[i].x)
                    inters[++n_inter] = { i, j, cows[i].x, cows[j].y, max(cows[j].y - cows[i].y, cows[i].x - cows[j].x), cows[j].y - cows[i].y == cows[i].x - cows[j].x ? 0 : (cows[j].y - cows[i].y < cows[i].x - cows[j].x ? 1 : 2) };
    sort(inters + 1, inters + n_inter + 1);
}

int stopped[maxn];
inline void buildTree() {
    for (int i = 1; i <= n_inter; ++i) {
        switch (inters[i].type) {
        case 1:
            if (stopped[inters[i].cow_e])
                break;
            if (stopped[inters[i].cow_n] && stopped[inters[i].cow_n] < inters[i].y)
                break;
            stopped[inters[i].cow_e] = inters[i].x;
            fa[inters[i].cow_e] = inters[i].cow_n;
            sons[inters[i].cow_n].push_back(inters[i].cow_e);
            break;
        case 2:
            if (stopped[inters[i].cow_n])
                break;
            if (stopped[inters[i].cow_e] && stopped[inters[i].cow_e] < inters[i].x)
                break;
            stopped[inters[i].cow_n] = inters[i].y;
            fa[inters[i].cow_n] = inters[i].cow_e;
            sons[inters[i].cow_e].push_back(inters[i].cow_n);
            break;
        }
    }
}

int sz[maxn];
int subTreeSize(const int x) {
    if (sz[x]) return sz[x];
    sz[x] = 1;
    for (int v : sons[x])
        sz[x] += subTreeSize(v);
    return sz[x];
}
inline void output() {
    for (int i = 1; i <= n; ++i)
        cout << subTreeSize(i) - 1 << '\n';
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
    input();
    findInters();
    buildTree();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}