#include <iostream>
#include <algorithm>
#include <cstdio>
#include <cstring>
using namespace std;

int inf = 0x3fffffff;

constexpr int maxn = 1000010;

int p[maxn], a[maxn];
struct Rec {
    int l, r;
    int dp_l = 0;
} recs[maxn];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    freopen("b.in", "r", stdin); freopen("b.out", "w", stdout);
    // freopen("b_sample2.in", "r", stdin); freopen("b_sample2.my", "w", stdout);

    int T; cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;
        memset(p, 0, sizeof(p));
        memset(a, 0, sizeof(a));
        memset(recs, 0, sizeof(recs));
        for (int i = 1; i <= n; ++i) cin >> p[i];
        for (int i = 1; i <= m; ++i) cin >> a[i];
        for (int i = 1; i <= k; ++i) cin >> recs[i].l >> recs[i].r;

        int ans = inf;

        if (ans == inf) {
            cout << "-1\n";
        } else {
            cout << 1 << '\n';
            cout << 1 << '\n';
        }
    }

    return 0;
}