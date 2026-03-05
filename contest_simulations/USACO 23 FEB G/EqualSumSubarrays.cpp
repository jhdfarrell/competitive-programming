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
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}

constexpr int maxn = 501, maxs = 250001;
constexpr ll inf_ll = 0x7f7f7f7f7f7f7f7fLL;

ll A[maxn], pres[maxn];
struct Sum {
    int l, r;
    ll sum;
    constexpr bool operator<(const Sum &oth) const {
        return sum < oth.sum;
    }
} sums[maxs];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n; cin >> n;
    rep(i, 1, n) cin >> A[i];
    rep(i, 1, n) pres[i] = pres[i - 1] + A[i];

    int n_sum = 0;
    rep(i, 0, n - 1) rep(j, i + 1, n) sums[++n_sum] = { i + 1, j, pres[j] - pres[i] };
    sort(sums + 1, sums + n_sum + 1);

    auto range = [](const int x, const int l, const int r) {
        return x >= l && x <= r;
    };
    auto umin = [](ll &rtn, const ll val) {
        if (val < rtn) rtn = val;
    };
    rep(i, 1, n) {
        ll mn = inf_ll;
        for (int j = 1, k = 0, p = 1; j <= n_sum; ++j) {
            if (p == j) {
                do ++p;
                while (range(i, sums[p].l, sums[p].r) && p <= n_sum);
            }
            if (range(i, sums[j].l, sums[j].r)) {
                if (k) umin(mn, abs(sums[j].sum - sums[k].sum));
                if (p <= n_sum) umin(mn, abs(sums[p].sum - sums[j].sum));
            } else k = j;
        }
        cout << mn << '\n';
    }

    return 0;
}