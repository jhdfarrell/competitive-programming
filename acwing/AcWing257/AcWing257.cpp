#include <iostream>
#include <algorithm>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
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

constexpr int maxn = 20010, maxm = 100010;

int n, fa[maxn << 1];
struct Side {
    int a, b, c;
    constexpr bool operator<(const Side &oth) const {
        return c > oth.c;
    }
}sides[maxm];

void init() {
    for (int i = 1; i <= (n << 1); ++i)
        fa[i] = i;
}
int find(const int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
void merge(const int a, const int b) {
    fa[find(a)] = find(b);
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> sides[i].a >> sides[i].b >> sides[i].c;
    sort(sides + 1, sides + m + 1);
    init();
    for (int i = 1; i <= m; ++i) {
        const auto side = sides[i];
        if (find(side.a) == find(side.b)) {
            cout << side.c << '\n';
            return 0;
        } else {
            merge(side.a, side.b + n);
            merge(side.a + n, side.b);
        }
    }
    cout << 0;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}