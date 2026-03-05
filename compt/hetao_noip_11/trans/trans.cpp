#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <cstdio>
#include <vector>
#include <string>
#include <cstring>
#include <iomanip>
#include <queue>
#include <stack>
#include <map>
#include <unordered_map>
#include <set>
#include <cassert>
using namespace std;
typedef long long ll;
typedef long double ldouble;
#define fi first
#define se second
// #define int ll
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;
constexpr int maxn = 100010;

int n, k;
struct Car {
    int u, v;
} cars[maxn];

ll glob_ans;

int m;
int pool[maxn * 2];
unordered_map<int, int> trans;

int diff_pos[maxn * 2], diff_neg[maxn * 2];

void solve() {
    rep(i, 1, m)
        diff_pos[i] += diff_pos[i - 1];
    per(i, m, 1)
        diff_neg[i] += diff_neg[i + 1];

    cerr << m << '\n';
    rep(i, 1, m)cerr << diff_pos[i] << ' ';
    cerr << '\n';
    rep(i, 1, m)cerr << diff_neg[i] << ' ';
    cerr << '\n';

    ll ans = 0LL;

    int l_pos = 1, r_pos = m;
    int l_neg = 1, r_neg = m;
    int cnt = 0;
    int lstpos = 0;
    while (true) {
        while (l_pos <= r_pos && diff_pos[l_pos] <= cnt)
            ++l_pos;
        while (l_pos <= r_pos && diff_neg[r_pos] <= cnt)
            --r_pos;
        while (l_neg <= r_neg && diff_pos[l_neg] <= cnt)
            ++l_neg;
        while (l_neg <= r_neg && diff_neg[r_neg] <= cnt)
            --r_neg;
        if (l_pos > r_pos && l_neg > r_neg)
            break;
        const int r = max(r_pos + 1, r_neg);
        if (lstpos != 0)
            ans += abs(pool[l_pos] - pool[lstpos]);
        ans += pool[r] - pool[l_pos];
        ans += pool[r] - pool[l_neg - 1];
        lstpos = l_neg - 1;
        ans += k * 2;
        ++cnt;
    }

    if (ans < glob_ans)
        glob_ans = ans;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    // freopen("trans.in", "r", stdin), freopen("trans.out", "w", stdout);
    // freopen("trans1.in", "r", stdin), freopen("trans1.out", "w", stdout);
    // freopen("trans2.in", "r", stdin), freopen("trans2.out", "w", stdout);
    // freopen("trans3.in", "r", stdin), freopen("trans3.out", "w", stdout);

    cin >> n >> k;
    rep(i, 1, n) {
        int u, v;
        cin >> u >> v;
        cars[i].u = u, cars[i].v = v;
        pool[++m] = u, pool[++m] = v;
    }

    auto mabs = [](ll x) -> ll {
        return x < 0LL ? -x : x;
    };

    if (n == 1) {
        cout << mabs((ll)cars[1].u - cars[1].v) + (ll)k << '\n';
        return 0;
    }

    sort(pool + 1, pool + m + 1);
    m = unique(pool + 1, pool + m + 1) - pool - 1;
    rep(i, 1, m)
        trans[pool[i]] = i;

    rep(i, 1, n) {
        const int u = trans[cars[i].u], v = trans[cars[i].v];
        if (v > u) {
            ++diff_pos[u];
            --diff_pos[v];
        } else {
            ++diff_neg[u];
            --diff_neg[v];
        }
    }

    glob_ans = inf_ll;
    solve();

    cout << glob_ans << '\n';

    return 0;
}
