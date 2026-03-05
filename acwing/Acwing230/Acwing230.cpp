#include <iostream>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
// #define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 1000010, mod = 1000000007;

int dp[maxn], fac[maxn];
ll anti_fac[maxn];

void exgcd(const int a, const int b, ll &x, ll &y) {
    if (!b) x = 1, y = 0;
    else exgcd(b, a % b, y, x), y -= (ll)x * (a / b);
    if (debug) cout << a << ',' << b << ' ' << x << ',' << y << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    dp[0] = 1, dp[1] = 0;
    for (int i = 2; i < maxn; ++i)
        dp[i] = ll(dp[i - 1] + dp[i - 2]) * (i - 1) % mod;
    fac[0] = anti_fac[0] = 1;
    for (int i = 1; i < maxn; ++i)
        fac[i] = (ll)fac[i - 1] * i % mod;
    for (int i = 1; i < maxn; ++i) {
        ll x, y;
        exgcd(mod, fac[i], y, x);
        anti_fac[i] = x >= mod ? x - mod : x;
    }

    int T, n, m;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        if (debug) cout << fac[n] << ' ' << anti_fac[m] << ' ' << anti_fac[n - m] << ' ' << dp[n - m] << '\n';
        const int ans = (ll)fac[n] * anti_fac[m] % mod * anti_fac[n - m] % mod * dp[n - m] % mod;
        cout << (ans >= 0 ? ans : ans + mod) << '\n';
    }
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}