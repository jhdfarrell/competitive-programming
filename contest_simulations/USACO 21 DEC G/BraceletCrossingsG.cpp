#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
#define fi first
#define se second
#define mp make_pair
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}
int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    auto inter = [](pair<pii, pii> seg1, pair<pii, pii> seg2) {
        if (seg1.fi.se < seg2.fi.se)
            return seg1.se.se >= seg2.se.se;
        return seg1.se.se <= seg2.se.se;
    };
    int T; cin >> T;
    while (T--) {
        constexpr int maxn = 51, maxm = 51;
        int n, m;
        cin >> n >> m;

        bool invalid = false;

        vector<vector<int>> app(n + 1), vis(m + 1, vector<int>(n * 2 + 1));
        vector<int> nv(m + 1);

        rep(i, 1, m) {
            cin >> nv[i];
            bool in_stk[maxn] = {};
            stack<int> stk;
            rep(j, 1, nv[i]) {
                cin >> vis[i][j];
                if (!in_stk[vis[i][j]]) app[vis[i][j]].push_back(i);
                if (in_stk[vis[i][j]] && stk.top() != vis[i][j])
                    invalid = true;
                if (invalid) continue;
                if (in_stk[vis[i][j]])
                    in_stk[stk.top()] = false, stk.pop();
                else stk.push(vis[i][j]), in_stk[vis[i][j]] = true;
            }
        }

        rep(i, 1, m) {
            bool in_stk[maxn] = {};
            stack<pair<int, pii>> stk;
            rep(j, 1, nv[i]) {
                if (in_stk[vis[i][j]] && stk.top().fi != vis[i][j])
                    invalid = true;
                if (invalid) continue;
                if (in_stk[vis[i][j]]) {
                    if (stk.top().se.fi < app[vis[i][j]].front() || stk.top().se.se > app[vis[i][j]].back())
                        invalid = true;
                    const int lim_mn = stk.top().se.fi, lim_mx = stk.top().se.se;
                    in_stk[stk.top().fi] = false, stk.pop();
                    if (!stk.empty()) stk.top().se.fi = min(stk.top().se.fi, lim_mn), stk.top().se.se = max(stk.top().se.se, lim_mx);
                } else stk.push(mp(vis[i][j], mp(app[vis[i][j]].front(), app[vis[i][j]].back()))), in_stk[vis[i][j]] = true;
            }
        }

        rep(i, 1, n)
            if (!app[i].empty() && *--app[i].end() - *app[i].begin() != (int)app[i].size() - 1)
                invalid = true;

        rep(i, 1, m - 1) {
            vector<pair<pii, pii>> segs;
            bool been[maxn] = {};
            rep(j, 1, nv[i])
                rep(k, 1, nv[i + 1])
                    if (vis[i][j] == vis[i + 1][k] && !been[vis[i][j]]) {
                        segs.push_back(mp(mp(i, j), mp(i + 1, k)));
                        been[vis[i][j]] = true;
                        break;
                    } else if (vis[i][j] == vis[i + 1][k])
                        been[vis[i][j]] = false;
            for (auto &segA : segs) {
                for (auto &segB : segs) {
                    if (segA == segB) break;
                    if (inter(segA, segB))
                        invalid = true;
                }
            }
        }

        if (invalid)
            cout << "NO\n";
        else cout << "YES\n";
    }

    return 0;
}