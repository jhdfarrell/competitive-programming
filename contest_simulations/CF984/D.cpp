#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    int T; cin >> T;
    while (T--) {
        int n, m; cin >> n >> m;
        vector<vector<int>> mp(n + 1, vector<int>(m + 1));
        for (int i = 1; i <= n; ++i) {
            string str; cin >> str;
            for (int j = 1; j <= m; ++j)
                mp[i][j] = str[j - 1] - 48;
        }
        int cnt = 0;
        for (int layer = 1; layer * 2 <= min(n, m); ++layer) {
            vector<int> flat;
            for (int j = layer; j <= m - layer + 1; ++j)
                flat.push_back(mp[layer][j]);
            for (int i = layer + 1; i < n - layer + 1; ++i)
                flat.push_back(mp[i][m - layer + 1]);
            for (int j = m - layer + 1; j >= layer; --j)
                flat.push_back(mp[n - layer + 1][j]);
            for (int i = n - layer; i > layer; --i)
                flat.push_back(mp[i][layer]);
            const int ln = flat.size();
            for (int i = 0; i < ln; ++i) flat.push_back(flat[i]);
            // for (int i = 0; i < flat.size(); ++i)cout << flat[i];
            // cout << '\n';
            auto count = [&flat](const int i) -> int {
                if (i < 3 || i >= flat.size()) return 0;
                return flat[i - 3] == 1 && flat[i - 2] == 5 && flat[i - 1] == 4 && flat[i] == 3;
            };
            vector<int> dp(flat.size(), 0);
            int ans = 0;
            for (int i = 3; i < flat.size(); ++i) {
                dp[i] = dp[i - 1] + count(i);
                if (i >= ln) ans = max(ans, dp[i] - dp[i - ln]);
                else ans = max(ans, dp[i]);
            }
            cnt += ans;
        }
        cout << cnt << '\n';
    }
    return 0;
}