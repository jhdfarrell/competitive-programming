#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <iomanip>
#define rep(i,l,r) for(int i = l; i <= r; ++i)
#define rev(i,r,l) for(int i = r; i >= l; --i)
using namespace std;
typedef pair<int, int> pii;
#define mp make_pair
#define fi first
#define se second
typedef long long ll;
#define int ll
inline void umax(int &rtn, const int val) {
    rtn = max(rtn, val);
}

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, m, k;
    cin >> n >> m >> k;
    struct Friend {
        int p, c, x;
        constexpr bool operator<(const Friend &oth) const {
            return x < oth.x;
        };
    };
    vector<Friend> fr(n + 1);
    rep(i, 1, n) cin >> fr[i].p >> fr[i].c >> fr[i].x;
    sort(fr.begin() + 1, fr.end());
    
    vector<vector<int>> f(n + 1, vector<int>(k + 1, 0));
    vector<vector<int>> g(n + 2, vector<int>(m + 1, 0));
    rep(i, 1, n) {
        rep(j, 0, k) {
            const int ice_cost = fr[i].c * fr[i].x;
            f[i][j] = f[i - 1][j];
            if (j >= ice_cost)
                umax(f[i][j], f[i - 1][j - ice_cost] + fr[i].p);
            if (j) umax(f[i][j], f[i][j - 1]);
        }
    }
    
    rev(i, n, 1) {
        rep(j, 0, m) {
            const int cost = fr[i].c;
            g[i][j] = g[i + 1][j];
            if (j >= cost)
                umax(g[i][j], g[i + 1][j - cost] + fr[i].p);
            if (j) umax(g[i][j], g[i][j - 1]);
        }
    }

    int ans = g[1][m];
    rep(i, 1, n) {
        umax(ans, f[i][k] + g[i + 1][m]);
        rep(j, 0, fr[i].c) {
            const int cost = j;
            const int ice_cost = (fr[i].c - j) * fr[i].x;
            if (ice_cost > k || cost > m) continue;
            umax(ans, f[i - 1][k - ice_cost] + g[i + 1][m - cost] + fr[i].p);
        }
    }
    
    cout << ans << '\n';

    return 0;
}