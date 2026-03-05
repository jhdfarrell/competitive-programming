#include <iostream>
#include <cstdio>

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

constexpr int maxn = 100010;

int a[maxn], f[maxn], g[maxn], s[maxn], que[maxn];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int n; cin >> n;
    for (int i = n; i; --i) cin >> a[i];
    for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + a[i];
    int lst_pop_lt = 0, lt = 1, rt = 0;
    for (int i = 1; i <= n; ++i) {
        while (lt <= rt && g[que[lt]] + s[que[lt]] <= s[i])
            lst_pop_lt = que[lt++];
        f[i] = f[lst_pop_lt] + 1;
        g[i] = s[i] - s[lst_pop_lt];
        while (lt <= rt && g[que[rt]] + s[que[rt]] >= g[i] + s[i])
            --rt;
        que[++rt] = i;
    }
    cout << f[n];
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}