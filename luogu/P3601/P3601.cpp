#include <iostream>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <cmath>
#include <cstdlib>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define per(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
// #define int ll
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

constexpr int mod = 666623333;
constexpr int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int max_sqrt = 1000010;

bool marked[max_sqrt];
int cnt_pr, prs[max_sqrt >> 1];

ll lft[max_sqrt], ans[max_sqrt];

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    ll L, R;
    cin >> L >> R;

    // linear prime selection
    rep(i, 2, max_sqrt - 1) {
        if (!marked[i]) prs[++cnt_pr] = i;
        for (int j = 1; j <= cnt_pr && prs[j] * i < max_sqrt; ++j) {
            marked[i * prs[j]] = true;
            if (!(i % prs[j]))
                break;
        }
    }

    rep(i, 1, R - L + 1)
        lft[i] = ans[i] = L + i - 1;

    rep(i, 1, cnt_pr) {
        const int p = prs[i];
        const ll fst_zero = (L + p - 1) / p * p;
        for (ll j = fst_zero; j <= R; j += p) {
            if (!(lft[j - L + 1] % p)) {
                lft[j - L + 1] /= p, ans[j - L + 1] = ans[j - L + 1] / p * (p - 1);
                while (!(lft[j - L + 1] % p))
                    lft[j - L + 1] /= p;
            }
        }
    }

    int res = 0;
    rep(i, 1, R - L + 1) {
        if (lft[i] > 1) ans[i] = ans[i] / lft[i] * (lft[i] - 1);
        res = mmod(res + ((L + i - 1) - (ans[i])) % mod);
    }
    cout << res << '\n';

    return 0;
}