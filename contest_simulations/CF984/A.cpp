#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        bool ans = true;
        auto mabs = [](const int x) {
            return x < 0 ? -x : x;
        };
        for (int i = 1; i < n; ++i)
            ans &= (mabs(a[i] - a[i + 1]) == 5 || mabs(a[i] - a[i + 1]) == 7);
        cout << (ans ? "YES" : "NO") << '\n';
    }
    return 0;
}