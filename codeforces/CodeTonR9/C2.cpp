#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// #define ONLINE_JUDGE
// int vis[1000000];
#define int ll
signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    
    // int x, m;
    // cin >> x >> m;
    // memset(vis, 0, sizeof vis);
    // for (int y = 1; y <= m; ++y)
    //     ++vis[x ^ y];
    // for (int i = 1; i <= m + 10; ++i)
    //     cout << vis[i] << ' ';
    // main();

    int T; cin >> T;
    while (T--) {
        int x; ll m;
        cin >> x >> m;

        ll ans = 0LL;
        for (int y = 1; y <= min((ll)x << 1LL, m); ++y) {
            if (!((x ^ y) % y))
                ++ans;
            if (!((x ^ y) % ((ll)x * y)))
                --ans;
        }
        // 1(y=x^1)~m-(x<<1)
        ans += (max(m - (x << 1), 0LL) / x);
        if (m - (x << 1) < x && m - (x << 1) >= 0LL) ++ans;
        for (ll xy = max(m - (x << 1) + 1, 0LL); xy <= m + (x << 1); ++xy)
            if ((xy ^ x) >= 1 && (xy ^ x) <= m && !(xy % x) && xy != x)
                ++ans;
        // 0 1 2 3 4
        // 1 0 3 2 5
        cout << ans << '\n';
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif
    return 0;
}