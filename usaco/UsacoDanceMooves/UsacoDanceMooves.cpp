#include <iostream>
#include <algorithm>
#include <set>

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
constexpr int maxm = 200010;

class UnionSet {
private:
    int fa[maxn];
public:
    inline void init(const int n) {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    int find(const int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    inline void merge(const int x, const int y) {
        fa[find(x)] = find(y);
    }
}st;

int n, m, sim[maxn], a[maxm], b[maxm];

set<int> reachInM[maxn];
inline void input() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        sim[i] = i;
        reachInM[i].insert(i);
    }
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i];
        reachInM[sim[a[i]]].insert(b[i]);
        reachInM[sim[b[i]]].insert(a[i]);
        swap(sim[a[i]], sim[b[i]]);
    }
}

inline void mergeAll() {
    st.init(n);
    for (int i = 1; i <= n; ++i)
        st.merge(i, sim[i]);
}

inline void countReach() {
    for (int i = 1; i <= n; ++i)
        if (st.find(i) != i)
            for (int rch : reachInM[i])
                reachInM[st.find(i)].insert(rch);
    for (int i = 1; i <= n; ++i)
        cout << reachInM[st.find(i)].size() << '\n';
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
    mergeAll();
    countReach();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}