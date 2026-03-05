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

        auto check = [&](const ll need) -> bool {
            ll costed = 0LL;
            per(i, n, 1) {
                const ll min_required = barns_by_a[i].a - need;

                if (i < n) {
                    costed += ((ll)barns_by_a[i + 1].a - barns_by_a[i].a) * (n - i);
                    // right_reduced += (ll)(barns[i + 1].a - barns[i].a);
                }

                ll add_cost = 0LL;
                rep(j, 1, i - 1) {
                    add_cost += max(0LL, min_required - barns_by_a[j].b);
                }
                rep(j, i, n) {
                    add_cost += max(0LL, min_required - (barns_by_a[j].b - (barns_by_a[j].a - barns_by_a[i].a)));
                }

                if (add_cost + costed <= m)
                    return true;

                if (costed > m)
                    return false;
            }

            rep(i, 1, n) {
                if (i > 1) {
                    costed += (i - 1LL) * ll((barns_by_b[i].b - (barns_by_b[i].a - barns_by_a[1].a)) - (barns_by_b[i - 1].b - (barns_by_b[i - 1].a - barns_by_a[1].a)));
                }

                const ll max_required = need + barns_by_b[i].b - (barns_by_b[i].a - barns_by_a[1].a);
                if ((barns_by_a[1].a - max_required) * (ll)n <= m - costed)
                    return true;

                if (costed > m)
                    return false;
            }

            return false;
        };

        ll lt, rt;
        // lt = -inf_ll, rt = inf_ll;
        lt = -100, rt = 100;
        while (lt <= rt) {
            const ll mid = lt + rt >> 1LL;
            if (check(mid))
                rt = mid - 1LL;
            else
                lt = mid + 1LL;
        }

        const ll ans = lt + 1LL;
        cout << ans << '\n';
    }

    return 0;
}




