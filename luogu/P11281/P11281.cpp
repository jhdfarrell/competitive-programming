#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int maxn = 1000010, mod = 998244353;

int p[maxn], dp[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int n; cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        if (p[i] && p[p[i]] && p[p[i]] != i) {
            cout << "0\n";
            return 0;
        } else if (p[i] && !p[p[i]]) p[p[i]] = i;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        cnt += (!p[i]);
    dp[0] = dp[1] = 1;
    for (int i = 2; i <= n; ++i)
        dp[i] = (dp[i - 1] + dp[i - 2] * ll(i - 1)) % mod;
    cout << dp[cnt];

    return 0;
}