#include <iostream>

#ifdef ONLINE_JUDGE
#define TEST
#else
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

constexpr int maxn = 300000, ext = 10;

ll dp[maxn + ext];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int N, f[6] = { };
    ll ans = 0;
    string str;

    cin >> str;
    N = str.length();
    str = "0" + str;

    for (int i = 1; i <= N; ++i) {
        switch (str[i]) {
        case 'b':
            f[0] = i;
            break;
        case 'e':
            f[5] = f[4];
            f[1] = f[0];
            break;
        case 's':
            f[3] = f[2];
            f[2] = f[1];
            break;
        case 'i':
            f[4] = f[3];
            break;
        }
        if (f[5])
            dp[i] = dp[f[5] - 1] + f[5];
        if(debug) cout << dp[i] << ' ';
        ans += dp[i];
    }
    cout << ans << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}