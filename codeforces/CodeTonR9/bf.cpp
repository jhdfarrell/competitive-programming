#include <bits/stdc++.h>
using namespace std;

#define ONLINE_JUDGE
int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        int ans = 0;
        for (int y = 1; y <= m; ++y)
            if (!((n ^ y) % n) || !((n ^ y) % y))++ans;
        cout << ans << '\n';
        // string str; cin >> str;
        // const int n = str.length();
        // str = " " + str;
        // bool ans = false;
        // for (int i = 1; i <= n && !ans; ++i)
        //     for (int j = 1; j <= i; ++j) {
        //         unordered_map<string, bool> vis;
        //         int cnt = 0;
        //         for (int k = j; k <= i; ++k) {
        //             for (int p = j; p <= k; ++p) {
        //                 if (!vis[str.substr(p, k - p + 1)]) {
        //                     vis[str.substr(p, k - p + 1)] = true;
        //                     ++cnt;
        //                 }
        //             }
        //         }
        //         if (!(cnt & 1)) {
        //             cout << "1\n";
        //             ans = true;
        //             break;
        //         }
        //     }
        // if (!ans) cout << "-1\n";
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif
    return 0;
}