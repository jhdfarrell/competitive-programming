#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cassert>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <vector>
using namespace std;

int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1) {
            rtn = rtn * base;
        }
        base = base * base, exp >>= 1;
    }
    return rtn;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, m, q;
    cin >> n >> m >> q;
    vector<int> a(n + 1, 0);
    for (int i = 1; i <= m; ++i) {
        int l, r;
        cin >> l >> r;
        for (int j = l; j <= r; ++j)
            a[j] = !a[j];
    }
    for (int i = 1; i <= q; ++i) {
        int l, r, k;
        cin >> l >> r >> k;
        int mx = 0;
        for (int v = l-1; v <= r; ++v) {
            int cnt_left = 0;
            for (int j = l; j <= v; ++j) {
                cnt_left += a[j];
            }
            if (cnt_left + r - v < k)
                break;
            if (cnt_left > k) {
                mx = max(mx, fstpow(2, k) - 1);
                break;
            }
            int ans = fstpow(2, k - cnt_left) * (fstpow(2, cnt_left) - 1);
            if (cnt_left + r - v != k)
                continue;
            for (int j = v + 1; j <= r; ++j) {
                ans += a[j] * fstpow(2, r-j);
            }
            mx = max(mx, ans);
        }
        cout << mx << '\n';
    }

    return 0;
}