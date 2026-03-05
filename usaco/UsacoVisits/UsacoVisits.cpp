#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 100005;

int n, vis[maxn];
pair<int, int> out[maxn];

inline void input() {
    int a, v;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a >> v;
        out[i] = { a,v };
    }
}

inline ll go(const int x) {
    int i;
    ll rtn = 0LL;
    
    for (i = x; !vis[i]; i = out[i].first) {
        if (!out[i].first)
            return rtn;
        vis[i] = x;
        rtn += out[i].second;
    }

    int y = i, mn = 0x7fffffff;
    if (vis[y] != x) return rtn;
    if (vis[y]) {
        bool flag = true;
        for (i = y; i != y || flag; i = out[i].first) {
            if (!out[i].first)
                return rtn;
            mn = min(out[i].second, mn),
            flag = false;
        }
    }
    
    return rtn - mn;
}
inline void output() {
    ll ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (!vis[i])
            ans += go(i);
    }
    cout << ans << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    output();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}