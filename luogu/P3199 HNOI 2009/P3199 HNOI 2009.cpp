#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <unordered_map>
#include <set>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    constexpr double inf_double = 10000100.0;

    int n, m;
    cin >> n >> m;
    
    vector<vector<pair<int, double>>> V(n + 1);
    for (int i = 1; i <= m; ++i) {
        int u, v; double w;
        cin >> u >> v >> w;
        V[u].push_back({ v, w });
    }
    
    auto spfa = [&n, &m, &V](const double &K) {
        vector<double> dis(n + 1, 0.0);
        queue<pair<int, double>> que;
        rep(u, 1, n) que.push({ u, 0.0 });
        int cnt = 0;
        const int lim = 3000000;
        while (!que.empty()) {
            if (++cnt > lim) return true;
            const int u = que.front().first;
            const double cur = que.front().second;
            que.pop();
            if (dis[u] != cur) continue;
            for (auto &vw : V[u]) {
                const int &v = vw.first;
                const double &w = vw.second - K;
                if (dis[u] + w < dis[v]) {
                    dis[v] = dis[u] + w;
                    que.push({ v, dis[v] });
                }
            }
        }
        return false;
    };
    
    auto binSearch = [](double lt, double rt, function<bool(const double &)> &&check) {
        const double eps = 0.000000001;
        while (rt - lt > eps) {
            const double mid = (lt + rt) / 2.0;
            if (check(mid)) rt = mid;
            else lt = mid;
        }
        return rt;
    };

    const double ans = binSearch(-inf_double, inf_double, spfa);
    cout << fixed << setprecision(8) << ans << '\n';

    return 0;
}