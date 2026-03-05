#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    int T; cin >> T;

    typedef long long ll;
    while (T--) {
        ll n; cin >> n;
        if (!~n) return 0;
        int mx_bit;
        auto query = [](const ll l, const ll r) {
            cout << "xor " << l << ' ' << r << endl;
            ll rtn; cin >> rtn;
            // ll rtn = 0LL;
            // 864691128455135232 576460752303423488 288230376151711744
            // if (l <= 864691128455135232 && 864691128455135232 <= r)
            //     rtn ^= 864691128455135232;
            // if (l <= 576460752303423488 && 576460752303423488 <= r)
            //     rtn ^= 576460752303423488;
            // if (l <= 288230376151711744 && 288230376151711744 <= r)
            //     rtn ^= 288230376151711744;
            // cout << rtn << '\n';
            if (!~rtn) exit(0);
            return rtn;
        };
        for (int k = 61; ~k; --k) {
            if (1LL << k > n) continue;
            const ll rtn = query(1LL << k, min(n, (1LL << k) - 1 + (1LL << k)));
            if (!~rtn) return 0;
            if (rtn) {
                mx_bit = k;
                break;
            }
        }
        ll c = (1LL << mx_bit + 1) - 1;
        for (int k = mx_bit - 1; ~k; --k) {
            if (c - (1LL << k) < 1) continue;
            if (c - (1LL << k) >= n) {
                c -= 1LL << k;
                continue;
            }
            const ll rtn = query(c - (1LL << k) + 1, min(c, n));
            if (!rtn) c -= 1LL << k;
        }
        ll b = c - 1;
        for (int k = 61; ~k; --k) {
            if (b - (1LL << k) < 1) continue;
            const ll rtn = query(b - (1LL << k) + 1, b);
            if (!rtn) b -= 1LL << k;
        }
        const ll a = query(1, b - 1);
        cout << "ans " << a << ' ' << b << ' ' << c << endl;
    }
    return 0;
}