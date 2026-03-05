#include <bits/stdc++.h>
using namespace std;

constexpr int inf = 0x3f3f3f3f;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        vector<int> suf(n + 2);
        suf[n + 1] = inf;
        for (int i = n; i >= 1; --i)
            suf[i] = min(suf[i + 1], a[i]);
        vector<int> lft, rgt;
        int mn_rgt = inf;
        for (int i = 1; i <= n; ++i) {
            if (a[i] == suf[i] && suf[i] <= mn_rgt) {
                lft.push_back(a[i]);
            } else {
                rgt.push_back(a[i] + 1);
                mn_rgt = min(mn_rgt, a[i] + 1);
            }
        }
        sort(rgt.begin(), rgt.end());
        for (int x : lft) cout << x << ' ';
        for (int x : rgt) cout << x << ' ';
        cout << '\n';
    }

    return 0;
}