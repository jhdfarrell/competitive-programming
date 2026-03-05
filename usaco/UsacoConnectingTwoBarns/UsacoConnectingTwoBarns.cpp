#include <iostream>
#include <algorithm>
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

constexpr int maxn = 100010;

class UnionSet {
private:
    int fa[maxn];
public:
    inline void init(const int n) {
        for (int i = 1; i <= n; ++i)
            fa[i] = i;
    }
    int find(const int x) {
        return fa[x] = (fa[x] == x ? x : fa[x] = find(fa[x]));
    }
    inline void merge(const int a, const int b) {
        fa[find(a)] = find(b);
    }
}st;

int n, m;
int goA[maxn], goB[maxn];

constexpr ll sqr(const int x) {
    return x * (ll)x;
}

inline void input() {
    int a, b;
    cin >> n >> m;
    st.init(n);
    while (m--) {
        cin >> a >> b;
        st.merge(a, b);
    }
}

inline ll solve() {
    ll ans = 0x7fffffffffffffff;
    for (int i = 1; i <= n; ++i)
        goA[i] = goB[i] = 0x3fffffff;
    int befA = 1, befB = -0x3fffffff;
    for (int i = 1; i <= n; ++i) {
        if (st.find(i) == st.find(1))
            befA = i;
        if (st.find(i) == st.find(n))
            befB = i;
        goA[st.find(i)] = min(i - befA, goA[st.find(i)]);
        goB[st.find(i)] = min(i - befB, goB[st.find(i)]);
    }
    befA = 0x3fffffff, befB = n;
    for (int i = n; i; --i) {
        if (st.find(i) == st.find(1))
            befA = i;
        if (st.find(i) == st.find(n))
            befB = i;
        goA[st.find(i)] = min(befA - i, goA[st.find(i)]);
        goB[st.find(i)] = min(befB - i, goB[st.find(i)]);
    }
    for (int i = 1; i <= n; ++i) {
        ans = min(sqr(goA[st.find(i)]) + sqr(goB[st.find(i)]), ans);
    }
    // int befA = 1, befB = -0x3fffffff;
    // for (int i = 1; i <= n; ++i) {
    //     if (st.find(i) == 1)
    //         befA = i;
    //     if (st.find(i) == n)
    //         befB = i;
    //     goA[st.find(i)] = min(goA[st.find(i)], i - befA);
    //     goB[st.find(i)] = min(goB[st.find(i)], i - befB);
    // }
    // befA = 0x3fffffff, befB = n;
    // for (int i = 1; i <= n; ++i) {
    //     if (st.find(i) == 1)
    //         befA = i;
    //     if (st.find(i) == n)
    //         befB = i;
    //     goA[st.find(i)] = min(goA[st.find(i)], befA - i);
    //     goB[st.find(i)] = min(goB[st.find(i)], i - befB - i);
    // }
    
    // ll ans = 0x7fffffffffffffff;
    // for (int i = 1; i <= n; ++i)
    //     ans = min(ans, sqr(goA[st.find(i)]) + sqr(goB[st.find(i)]));
    return ans;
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
    int T;
    
    cin >> T;
    while (T--) {
        input();
        cout << solve() << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}