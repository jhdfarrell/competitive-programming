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

constexpr int maxn = 1000010, mod = 1000000007;
int prod[maxn], rev_prod[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    prod[0] = 1, rev_prod[0] = 1;
    auto fstPow = [](int base, int exp) -> int {
        int rtn = 1;
        while (exp) {
            if (exp & 1) rtn = (ll)rtn * base % mod;
            base = (ll)base * base % mod, exp >>= 1;
        }
        return rtn;
    };
    auto revProd = [&fstPow](const int prod) -> int {
        return fstPow(prod, mod - 2);
    };
    rep(i, 1, maxn - 1)
        prod[i] = (ll)prod[i - 1] * i % mod,
        rev_prod[i] = (ll)rev_prod[i - 1] * revProd(i) % mod;
    auto C = [](const int num, const int chose) -> int {
        return (ll)prod[num] * rev_prod[num - chose] % mod * rev_prod[chose] % mod;
    };

    int n; cin >> n;
    vector<int> A(n + 1);
    rep(i, 1, n) cin >> A[i], A[i] >>= 1;
    
    int ans = 1;
    rep(i, 2, n) {
        if (!A[i]) break;
        const int mn = min(A[i - 1], A[i]);
        // cout << ans << ' ' << C(A[i - 1], mn) << ' ' << fstPow(mn, A[i] - mn) << ' ' << rev_prod[A[i] - mn] << '\n';
        ans = (ll)ans * C(A[i - 1], mn) % mod * (A[i] > A[i - 1] ? C(A[i] - 1, A[i - 1] - 1) : 1) % mod;
    }
    cout << ans << '\n';
    // main();
    return 0;
}