#include <iostream>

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

constexpr int maxn = 100000, mlg = 59, ext = 5;

struct UnionSets {
    int fa[maxn + ext];
    void init(const int n) {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    int find(const int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    void merge(const int a, const int b) {
        fa[find(a)] = find(b);
    }
}union_sets[mlg + ext];

signed main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int N, M, Q, u, v; ll V, w;
    
    cin >> N >> M >> Q >> V;
    for (int k = mlg + 1; ~k; --k)
        union_sets[k].init(N);
    while (M--) {
        cin >> u >> v >> w;
        if ((w & V) >= V)
            union_sets[mlg + 1].merge(u, v);
        for (int k = mlg; ~k; --k)
            if ((w & 1LL << k) > (V & 1LL << k))
                union_sets[k].merge(u, v);
            else if ((w & 1LL << k) < (V & 1LL << k))
                break;
    }
    
    while (Q--) {
        cin >> u >> v;
        for (int k = mlg + 1; ~k; --k) {
            if (union_sets[k].find(u) == union_sets[k].find(v)) {
                cout << "Yes\n";
                break;
            }
            if (!k) cout << "No\n";
        }
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}