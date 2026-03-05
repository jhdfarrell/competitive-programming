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
        constexpr int maxa = 25000;
        int n, m = 0; cin >> n;
        vector<int> a(n + 1), vis(maxa + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        sort(++a.begin(), a.end());
        vis[0] = 1;
        for (int i = 1; i <= n; ++i) {
            if (vis[a[i]]) continue;
            ++m;
            for (int j = 0, k; j < a[i]; ++j) {
                for (k = j; k <= maxa && !vis[k]; k += a[i]);
                for ( ; k <= maxa; k += a[i])
                    vis[k] = 1;
            }
        }
        cout << m << '\n';
    }

    return 0;
}