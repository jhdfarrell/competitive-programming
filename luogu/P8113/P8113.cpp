#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(++a.begin(), a.end());
    int mx = 0;
    for (int i = 1; i <= n; ++i)
        if (a[i] * ll(i - 1) >= (ll)m * mx)
            ++mx;
    sort(a.rbegin(), --a.rend());
    int mn = 0;
    for (int i = 1; i <= n; ++i)
        if (a[i] * ll(i - 1) < (ll)m * (i - 1) - (ll)m * mn)
            ++mn;
    ll ans1_int = (ll)m * mx * 100 / n, ans1_rem = (ll)m * mx * 1000 / n % 10;
    ll ans2_int = (ll)m * (n - mn) * 100 / n, ans2_rem = (ll)m * (n - mn) * 1000 / n % 10;
    auto round = [](ll &integ, const bool cont) {
        if (cont) ++integ;
    };
    auto fix2 = [](const ll num) -> string {
        string rtn;
        rtn += char(num / 10 + '0');
        rtn += char(num % 10 + '0');
        return rtn;
    };
    round(ans1_int, ans1_rem >= 5 && (ans1_rem > 5 || (ll)m * mx * 1000 % n != 0));
    round(ans2_int, ans2_rem >= 5 && (ans2_rem > 5 || (ll)m * (n - mn) * 1000 % n != 0));
    cout << max(0LL, ans1_int / 100) << '.' << fix2(ans1_int % 100) << ' ';
    cout << max(0LL, ans2_int / 100) << '.' << fix2(ans2_int % 100) << '\n';

    return 0;
}