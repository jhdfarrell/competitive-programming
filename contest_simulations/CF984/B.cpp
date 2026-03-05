#include <bits/stdc++.h>
using namespace std;

constexpr int maxn = 200010;
int b[maxn], c[maxn], pool[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    int T; cin >> T;
    while (T--) {
        int n, k; cin >> n >> k;
        for (int i = 1; i <= k; ++i)
            cin >> b[i] >> c[i], pool[b[i]] += c[i];
        sort(pool + 1, pool + k + 1, greater<int>());
        long long ans = 0LL;
        for (int i = 1; i <= n; ++i)
            ans += pool[i];
        cout << ans << '\n';
        for (int i = 1; i <= k; ++i)
            pool[i] = 0;
    }
    return 0;
}