#include <iostream>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <vector>
#include <cmath>
#include <cstdlib>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define per(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
#define int ll
typedef long double ld;

#define gc() getchar()
template <typename T>
inline void read(T & rtn) {
    char c;
    do c = gc();
    while (c < '0' || c > '9');
    rtn = 0;
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = gc();
}

constexpr int mod = 1000000007;
constexpr int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int maxn = 300010, mlg = 20;

int n, a[maxn], st[mlg][maxn], lg2[maxn];

inline void initSt() {
    lg2[0] = -1;
    rep(i, 1, n)
        lg2[i] = lg2[i >> 1] + 1;
    rep(k, 1, mlg - 1) {
        rep(i, 1, n) {
            if (1 + (1 << k) - 1 > n) break;
            st[k][i] = st[k - 1][i] + st[k - 1][i + (1 << k - 1)];
        }
    }
}

inline int querySum(int l, const int r) {
    int sum = 0;
    for (int k = lg2[r - l + 1]; ~k; k = lg2[r - l + 1])
        sum += st[k][l], l += (1 << k);
    return sum;
}

inline int binarySearch(int lt, int rt, function<bool(int)> &&check) {
    while (lt <= rt) {
        const int mid = lt + rt >> 1;
        if (check(mid)) lt = mid + 1;
        else rt = mid - 1;
    }
    return lt - 1;
}

ll pre_full[maxn];

inline ll query(const ll ind) {
    const int full_cnt = binarySearch(0, n, [ind](const int cnt) { return (n + n - cnt + 1) * cnt <= ind * 2; });
    const int lft = ind - (n + n - full_cnt + 1) * full_cnt / 2;
    const ll rtn = pre_full[full_cnt] + (ll)st[0][full_cnt + 1] * lft - querySum(full_cnt + 2, full_cnt + lft + 1);
    return rtn;
}

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    cin >> n;
    rep(i, 1, n) cin >> a[i];
    per(i, n, 1) st[0][i] = st[0][i + 1] + a[i];
    initSt();
    rep(i, 1, n) {
        pre_full[1] += a[i] * (n - i + 1);
        pre_full[i + 1] -= a[i] * (n - i + 1);
    }
    rep(i, 1, n)
        pre_full[i] += pre_full[i - 1];
    rep(i, 1, n)
        pre_full[i] += pre_full[i - 1];
    int q; cin >> q;
    while (q--) {
        ll l, r;
        cin >> l >> r;
        const ll ans = query(r) - query(l - 1);
        cerr << "ans: ";
        cout << ans << '\n';
    }

    return 0;
}