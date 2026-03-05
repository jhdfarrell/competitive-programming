// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <cstdlib>
#include <cassert>
#include <set>
#include <map>
#include <unordered_map>
#include <functional>
#include <vector>
using namespace std;
typedef long long ll;

constexpr int inf_int = 0x3f3f3f3f;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

#define fi first
#define se second
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int n;
        ll m;
        cin >> n >> m;
        struct Barn {
            int a, b;
        };
        vector<Barn> barns_by_a(n + 1, Barn({ 0, 0 }));
        rep(i, 1, n)
            cin >> barns_by_a[i].a;
        rep(i, 1, n)
            cin >> barns_by_a[i].b;
        sort(barns_by_a.begin() + 1, barns_by_a.begin() + n + 1, [](auto& a, auto& b) { return a.a < b.a; });
        vector<Barn> barns_by_b = barns_by_a;
        sort(barns_by_b.begin() + 1, barns_by_b.begin() + n + 1, [](auto& a, auto& b) { return a.b < b.b; });

        ll ans = inf_ll;

        for (int i = n; i >= 1; --i) {
            for (int j = 1; j <= n; ++j) {
                const int buy_low = barns_by_b[j].b, buy_hig = barns_by_a[i].a;
                int cnt_low = 0, cnt_hig = 0, cnt_both = 0;
                ll cost = 0LL;
                rep(k, 1, n) {
                    if (barns_by_a[k].b <= buy_low)
                        ++cnt_low, cost += buy_low - barns_by_a[k].b;
                    if (barns_by_a[k].a >= buy_hig)
                        ++cnt_hig, cost += barns_by_a[k].a - buy_hig;
                    if (barns_by_a[k].b <= buy_low && barns_by_a[k].a >= buy_hig)
                        ++cnt_both, cost -= min(buy_low - barns_by_a[k].b, barns_by_a[k].a - buy_hig);
                }
                if (cost > m)
                    continue;
                const ll cont = buy_hig - buy_low - max((m - cost) / min(cnt_low, cnt_hig), 2 * (m - cost) / (cnt_low + cnt_hig - cnt_both));
                ans = min(ans, cont);
            }
        }

        cout << ans << '\n';
    }

    return 0;
}




