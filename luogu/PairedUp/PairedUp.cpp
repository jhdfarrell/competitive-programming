#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
#define fi first
#define se second
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;
template <typename T>
inline void umax(T &rtn, const T val) {
    if (val > rtn) rtn = val;
}
template <typename T>
inline void umin(T &rtn, const T val) {
    if (val < rtn) rtn = val;
}

constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T, n, k;
    cin >> T >> n >> k;
    vector<pii> pts(n + 1);
    rep(i, 1, n) cin >> pts[i].fi >> pts[i].se;

    auto avai = [&k](const int a, const int b) {
        return b >= a ? b - a <= k : a - b <= k;
    };

    if (T == 1) {
        ll sum = 0LL;
        rep(i, 1, n) sum += pts[i].se;
        vector<ll> dp(n + 1, 0LL);
        rep(i, 1, n) {
            dp[i] = dp[i - 1];
            if (i >= 2 && avai(pts[i - 1].fi, pts[i].fi)) umax(dp[i], dp[i - 2] + pts[i - 1].se + pts[i].se);
            if (i >= 3 && avai(pts[i - 2].fi, pts[i].fi)) umax(dp[i], dp[i - 3] + pts[i - 2].se + pts[i].se);
        }
        cout << sum - dp[n] << '\n';
    } else {
        vector<vector<ll>> dp(n + 1, vector<ll>(2, -inf_ll));
        dp[0][0] = 0LL;
        for (int i = 1, lim = 0; i <= n; ++i) {
            while (!avai(pts[lim + 1].fi, pts[i].fi)) ++lim;
            const bool con_l_r = (i > 1 && i < n && avai(pts[i - 1].fi, pts[i + 1].fi));
            const bool con_l_t = (i == 1 || avai(pts[i - 1].fi, pts[i].fi));
            const bool con_t_r = (i == n || avai(pts[i].fi, pts[i + 1].fi));
            if (i & 1) {
                if (con_t_r) umax(dp[i][0], dp[i - 1][0]);
                if (con_l_t) umax(dp[i][1], dp[i - 1][1]);
                if (con_l_r) umax(dp[i][0], dp[lim][1] + pts[i].se);
                umax(dp[i][1], dp[lim][0] + pts[i].se);
            } else {
                if (con_l_t) umax(dp[i][0], dp[i - 1][0]);
                if (con_t_r) umax(dp[i][1], dp[i - 1][1]);
                umax(dp[i][0], dp[lim][1] + pts[i].se);
                if (con_l_r) umax(dp[i][1], dp[lim][0] + pts[i].se);
            }
        }
        cout << (n & 1 ? dp[n][1] : dp[n][0]) << '\n';
    }

    return 0;
}