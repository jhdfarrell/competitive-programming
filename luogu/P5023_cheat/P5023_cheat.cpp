#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int maxm = 1000010;

constexpr int ans[9][10] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 2, 4, 8, 16, 32, 64, 128, 256 },
    { 0, 4, 12, 36, 108, 324, 972, 2916, 8748 },
    { 0, 8, 36, 112, 336, 1008, 3024, 9072, 27216 },
    { 0, 16, 108, 336, 912, 2688, 8064, 24192, 72576 },
    { 0, 32, 324, 1008, 2688, 7136, 21312, 63936, 191808 },
    { 0, 64, 972, 3024, 8064, 21312, 56768, 170112, 510336 },
    { 0, 128, 2916, 9072, 24192, 63936, 170112, 453504, 1360128 },
    { 0, 256, 8748, 27216, 72576, 191808, 510336, 1360128, 3626752, 10879488 }
};

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    constexpr int mod = 1000000007;
    int n, m; cin >> n >> m;
    if (n == 1) {
        int ans = 1;
        for (int i = 1; i <= m; ++i)
            ans = (ans << 1) % mod;
        cout << ans;
    } else if (m <= 8 || n == 8 && m == 9) {
        cout << ans[n][m];
    } else {
        int ans = (n < 8 ? ::ans[n][8] : ::ans[n][9]);
        for (int i = (n < 8 ? 9 : 10); i <= m; ++i)
            ans = ans * 3LL % mod;
        cout << ans;
    }

    return 0;
}