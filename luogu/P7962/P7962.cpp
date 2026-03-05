#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;
typedef long long ll;

constexpr int maxn = 10010, maxa = 610, maxs = maxn * maxa;
constexpr ll infll = 0x3f3f3f3f3f3f3f3fLL;

int a[maxn], d[maxn], sd[maxs];
ll dp[maxa * maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif

    int n; cin >> n;
    int mxa = 0;
    for (int i = 1; i <= n; ++i)
        cin >> a[i], d[i] = a[i] - a[i - 1], mxa = max(mxa, a[i]);
    sort(d + 2, d + n + 1);
    for (int i = 2; i <= n; ++i)
        sd[i] = sd[i - 1] + d[i];

    memset(dp, 0x3f, sizeof dp);
    int suma = a[1];
    for (int i = 2; i <= n; ++i) {
        suma += max(a[1] + sd[i], a[1] + d[i] * (i - 1));
        if (!d[i]) continue;
        if (!d[i - 1] || i == 2)
            dp[a[1] * (i - 1)] = (ll)a[1] * a[1] * (i - 1);
        for (int j = suma; ~j; --j) {
            if (dp[j] == infll) continue;
            if (j + a[1] + sd[i] < maxs) dp[j + a[1] + sd[i]] = min(dp[j + a[1] + sd[i]], dp[j] + ll(a[1] + sd[i]) * (a[1] + sd[i]));
            if (j + a[1] + d[i] * (i - 1) < maxs) dp[j + a[1] + d[i] * (i - 1)] = min(dp[j + a[1] + d[i] * (i - 1)], dp[j] + (ll)d[i] * d[i] * (i - 2) + (ll(j - a[1]) * d[i] << 1LL) + (a[1] + d[i]) * (a[1] + d[i]));
            dp[j] = infll;
        }
    }
    ll ans = infll;
    for (int j = 0; j <= suma; ++j)
        if (dp[j] < infll)
            ans = min(ans, n * dp[j] - (ll)j * j);
    cout << ans;

    return 0;
}