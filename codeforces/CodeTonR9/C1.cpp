#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int x;
        ll m; cin >> x >> m;
        int ans = 0;
        for (int y = 1; y <= min((ll)x << 1LL, m); ++y) {
            if (y == x) continue;
            if (!(x % (y ^ x)) || !(y % (y ^ x)))
                ++ans;
        }
        cout << ans << '\n';
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif
    return 0;
}