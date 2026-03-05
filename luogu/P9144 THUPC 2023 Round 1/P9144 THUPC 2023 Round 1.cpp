#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <functional>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}

constexpr ld eps = 0.0000000001;
inline ld binarySearch(ld lt, ld rt, function<bool(ld)> &&check) {
    while (rt - lt > eps) {
        const ld mid = (lt + rt) / 2;
        if (check(mid)) lt = mid;
        else rt = mid;
    }
    return lt;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, m, c;
    cin >> n >> m >> c;
    vector<int> s1(n + 1), s2(n + 1), u0(n + 1), u1(n + 1), u2(n + 1), v0(n + 1), v1(n + 1), v2(n + 1);
    rep(i, 1, n) cin >> s1[i] >> s2[i] >> u0[i] >> u1[i] >> u2[i] >> v0[i] >> v1[i] >> v2[i];

    vector<ld> f(m + 1);
    f[0] = 1.0;
    rep(i, 1, m) {
        function<ld(int, int, ld)> dfs = [f, i, &dfs, n, m, c, s1, s2, u0, u1, u2, v0, v1, v2](int cur, int score, ld fi) -> ld {
            if (cur == n + 1) {
                return score <= i ? score ? f[i - score] : fi : 0.0;
            }
            const int rscore = score * c / 100;
            const ld goA = dfs(cur + 1, score + s1[cur], fi);
            const ld goB = dfs(cur + 1, score + s2[cur], fi);
            const ld choiceE = (cur > 1 && score <= i ? score ? f[i - score] : fi : 0.0);
            const ld choiceA = (u0[cur] * (rscore <= i ? rscore ? f[i - rscore] : fi : 0.0) + u1[cur] * goA + u2[cur] * goB) / (u0[cur] + u1[cur] + u2[cur]);
            const ld choiceB = (v0[cur] * (rscore <= i ? rscore ? f[i - rscore] : fi : 0.0) + v1[cur] * goA + v2[cur] * goB) / (v0[cur] + v1[cur] + v2[cur]);
            return max(choiceE, max(choiceA, choiceB));
        };
        auto check = [&dfs, &f, i](ld fi) {
            const ld p = dfs(1, 0, fi);
            return p >= fi;
        };
        f[i] = binarySearch(0.0, 1.0, check);
        cout << fixed << setprecision(10) << f[i] << ' ';
    }

    return 0;
}