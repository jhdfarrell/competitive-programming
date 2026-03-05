#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int exgcd(const int a, const int b, int& x, int& y) {
    if (!b) return x = 1, y = 0, a;
    const int rtn = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return rtn;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    ll a, b; cin >> a >> b;
    ll lt = 1, rt = 1000000000LL;
    int delta_x, delta_y;
    exgcd(a, b, delta_x, delta_y);
    if (delta_y < 0) {
        const ll shift_in_tot = (-delta_y + a - 1) / a * a * b;
        delta_y += shift_in_tot / b;
        delta_x -= shift_in_tot / a;
    } else {
        const ll shift_in_tot = -delta_x / b * b * a;
        delta_x += shift_in_tot / a;
        delta_y -= shift_in_tot / b;
    }
    while (lt <= rt) {
        const ll mid = lt + rt >> 1;
        if (a * mid > (b * (1LL - mid) / delta_x + 1LL) * delta_y)
            lt = mid + 1LL;
        else rt = mid - 1LL;
    }
    cout << b * (1LL - lt + 1LL) / delta_x + 1LL;
    // main();
    return 0;
}