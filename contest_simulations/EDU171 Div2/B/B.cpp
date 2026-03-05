#include <iostream>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <vector>
#include <set>
#include <cmath>
#include <cstdlib>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define per(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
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

constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

inline ll binarySearch(ll lt, ll rt, function<bool(ll)> &&check) {
    while (lt <= rt) {
        const ll mid = lt + rt >> 1LL;
        if (check(mid)) rt = mid - 1LL;
        else lt = mid + 1LL;
    }
    return rt + 1LL;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<ll> a(n + 2, 0LL);
        rep(i, 1, n) cin >> a[i];
        if (n == 1) {
            cerr << "ans: ";
            cout << "1\n";
            continue;
        }
        auto goIt = [n, a](const int l, const int r, const ll k, const int exp) {
            vector<pair<ll, ll>> pairs;
            ll lst_pos = 0LL;
            rep(i, 1, n) {
                if (i == exp) continue;
                if (lst_pos) pairs.push_back({ lst_pos, a[i] }), lst_pos = 0LL;
                else lst_pos = a[i];
            }
            for (auto p : pairs) {
                if (p.second - p.first > k)
                    return false;
            }
            return true;
        };
        auto check = [n, a, goIt](const ll k) {
            if (!(n & 1)) return goIt(1, n, k, 0);
            vector<int> lft_emp(n + 1, 0), rig_emp(n + 1, 0);
            ll lst = a[1];
            lft_emp[1] = (a[1] != 0LL);
            rep(i, 2, n) {
                if (a[i] != a[i - 1] + 1LL)
                    lst = a[i] - 1LL;
                lft_emp[i] = (a[i] - lst <= k);
            }
            lst = a[n];
            rig_emp[n] = (a[n] != 1000000000000000000LL);
            per(i, n - 1, 1) {
                if (a[i] != a[i + 1] - 1LL)
                    lst = a[i] + 1LL;
                lft_emp[i] = (lst - a[i] <= k);
            }
            for (int i = 1; i <= n; ++i) {
                if (!lft_emp[i] && !rig_emp[i])
                    continue;
                if (goIt(1, n, k, i)) return true;
            }
            return false;
        };
        const ll ans = binarySearch(1LL, inf_ll, check);
        cerr << "ans: ";
        cout << ans << '\n';
    }

    return 0;
}