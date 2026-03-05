#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n, m;
    cin >> n >> m;
    vector<ld> P(n + 1);
    for (int i = 1, tmp; i <= n; ++i)
        cin >> tmp, P[i] = tmp / 100.0;
    vector<ld> g(n + 1, 0.0);
    g[0] = 1.0;
    for (int i = 1; i <= n; ++i) {
        for (int j = i; j >= 1; --j)
            g[j] = g[j - 1] * P[i] + g[j] * (1.0 - P[i]);
        g[0] = g[0] * (1.0 - P[i]);
    }
    ld proc = 0.0, cur = 1.0;
    for (int i = 1; i <= 100000; ++i)
        proc += cur * (1 - g[0]) * i, cur *= g[0];
    ld standard_sum = 0.0;
    for (int i = 1; i <= n; ++i)
        standard_sum += g[i];
    for (int i = 1; i <= n; ++i)
        g[i] = g[i] / standard_sum;
    vector<ld> f(m + 1, 0.0);
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            const int fr = max(i - j, 0);
            f[i] += (f[fr] + proc) * g[j];
        }
    }
    cout << fixed << setprecision(20) << f[m] << '\n';

    return 0;
}