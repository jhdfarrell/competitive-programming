#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr ll infll = 0x3f3f3f3f3f3f3f3fLL;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<pair<int, int>> cols(n + 1);
        for (int i = 1; i <= n; ++i) cin >> cols[i].first;
        for (int i = 1; i <= n; ++i) cin >> cols[i].second;
        ll ans = -infll;
        ll sum_max = 0LL;
        for (int i = 1; i <= n; ++i)
            sum_max += max(cols[i].first, cols[i].second);
        for (int i = 1; i <= n; ++i) {
            const ll cur = sum_max - max(cols[i].first, cols[i].second) + cols[i].first + cols[i].second;
            ans = max(ans, cur);
        }
        cout << ans << '\n';
    }

    return 0;
}