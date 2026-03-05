#include <iostream>
#include <vector>
#include <cstring>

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

constexpr int maxn = 10000, ext = 10;

bool is_pr[maxn + ext];
int app[maxn + ext];
pair<int, int> n_pd[maxn + ext];

constexpr int max(const int a, const int b) { return a > b ? a : b; }
constexpr ll comb4(const int x) { return x >= 4 ? x * (x - 1LL) * (x - 2LL) * (x - 3LL) / 2LL / 3LL / 4LL : 0LL; }

void addApp(const int x) {
    for (int i = 1; i * i <= x; ++i) {
        if (x % i) continue;
        ++app[i], app[x / i] += (i * i != x);
    }
}

bool judgePrime(const int x) {
    for (int i = 2; i * i <= x; ++i)
        if (!(x % i))
            return false;
    return true;
}

bool valid(const int x) {
    for (int i = 2; i * i <= x; ++i)
        if (!(x % i) && !(x / i % i))
            return false;
    return true;
}
int countPd(const int x) {
    int rtn = 0;
    for (int i = 1; i * i <= x; ++i) {
        if (x % i) continue;
        if (is_pr[i]) ++rtn;
        if (i * i != x && is_pr[x / i]) ++rtn;
    }
    return rtn;
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    for (int i = 2; i <= maxn; ++i)
        is_pr[i] = judgePrime(i);
    int cnt = 0;
    for (int i = 2; i <= maxn; ++i)
        if (valid(i))
            n_pd[++cnt] = { i, countPd(i) };
    
    int n, a, mx;
    while (cin >> n) {
        memset(app, 0, sizeof(app));
        
        ll ans = comb4(n);
        mx = 0;
        while (n--) {
            cin >> a;
            mx = max(a, mx);
            addApp(a);
        }
        
        for (int i = 1; n_pd[i].first <= mx && i <= cnt; ++i) {
            const int f = n_pd[i].first, s = n_pd[i].second;
            if (s & 1) ans -= comb4(app[f]);
            else ans += comb4(app[f]);
            if (debug) cout << f << ' ' << s << ' ' << app[f] << ' ' << comb4(app[f]) << '\n';
        }
        
        cout << ans << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}