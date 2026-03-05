#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    int n, k, q; cin >> n >> k >> q;
    vector<vector<int>> a(k + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= k; ++j)
            cin >> a[j][i], a[j][i] |= a[j][i - 1];
    for (int i = 1, m; i <= q; ++i) {
        cin >> m;
        int mn = 1, mx = n;
        for (int j = 1; j <= m; ++j) {
            int r, c; char o;
            cin >> r >> o >> c;
            if (o == '<') mx = min(mx, int(lower_bound(a[r].begin(), a[r].end(), c) - a[r].begin()) - 1);
            else mn = max(mn, int(upper_bound(a[r].begin(), a[r].end(), c) - a[r].begin()));
        }
        if (mn > mx) cout << "-1\n";
        else cout << mn << '\n';
    }
    return 0;
}