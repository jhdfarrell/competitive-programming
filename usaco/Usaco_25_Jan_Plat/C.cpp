#include <iostream>
#include <algorithm>
#include <set>
#include <unordered_map>
#include <vector>
#include <stack>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <string>
#include <map>
#include <cassert>
using namespace std;

#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
// #define ONLINE_JUDGE
typedef long long ll;
#define int ll

constexpr int maxn = 2000010;

constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

constexpr int mod = 1000000007;

int fstpow(int b, int e) {
    b %= mod;
    int r = 1;
    while (e) {
        if (e & 1)
            r = (ll)r * b % mod;
        b = (ll)b * b % mod, e >>= 1;
    }
    return r;
}

int rev(int x) {
    x %= mod;
    return fstpow(x, mod - 2);
}

int p[maxn], tp[maxn], n, m;
vector<int> campers, coaches;

int anses[maxn], by_add[maxn];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n >> m;
    rep(i, 1, n) {
        cin >> p[i] >> tp[i];
        if (tp[i] == 0)
            campers.push_back(p[i]);
        else
            coaches.push_back(p[i]);
    }

    auto count_campers = [](int l, int r) {
        const auto it_l = lower_bound(campers.begin(), campers.end(), l);
        const auto it_r = --upper_bound(campers.begin(), campers.end(), r);
        return int(it_r - it_l) + 1;
    };

    ll ans = 0LL;

    int coeff = 1;
    int sum_1 = 1, sum_2 = 0;
    for (int i = 0, j = 0, q = 0; i < coaches.size(); ++i) {
        const int pos = coaches[i];

        int cnt = 0;
        while (j < campers.size() && campers[j] < pos) {
            ++cnt;
            ++j;
        }

        if (i > 0) {

            coeff = (ll)coeff * fstpow(2, cnt) % mod;

            sum_2 = (sum_2 * (ll)fstpow(2, cnt)) % mod;

            while (q < i && coaches[q] + m < pos) {
                sum_1 = (sum_1 + anses[q]) % mod;
                sum_2 = (sum_2 - anses[q] * (ll)by_add[q] % mod * (ll)coeff) % mod;
                ++q;
            }
        }

        const int controlled = count_campers(pos, pos + m);
        anses[i] = ((ll)sum_1 * fstpow(2, controlled) + (ll)sum_2 * fstpow(2, controlled)) % mod;

        by_add[i] = (ll)rev(fstpow(2, controlled)) * rev(coeff) % mod;
        sum_2 = (sum_2 + anses[i] * (ll)rev(fstpow(2, controlled))) % mod;

        ans = (ans + anses[i]) % mod;
    }

    ans = (ans % mod + mod) % mod;

    // rep(i, 0, coaches.size() - 1) {
    //     cerr << (anses[i] % mod + mod) % mod << ' ';
    // }
    cerr << '\n';

    cout << ans << '\n';

    return 0;
}



