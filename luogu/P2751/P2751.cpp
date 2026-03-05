#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n, m1, m2;
    cin >> n >> m1 >> m2;
    struct Work {
        int t, d;
        constexpr bool operator<(const Work &oth) const {
            return t > oth.t;
        }
    };
    vector<int> A(m1 + 1), B(m2 + 1);
    for (int i = 1; i <= m1; ++i)
        cin >> A[i];
    for (int i = 1; i <= m2; ++i)
        cin >> B[i];
    priority_queue<Work> heap;
    for (int i = 1; i <= m1; ++i)
        heap.push((Work){ A[i], A[i] });
    vector<int> f(n + 1), g(n + 1);
    for (int i = 1; i <= n; ++i) {
        const Work top = heap.top(); heap.pop();
        f[i] = top.t;
        heap.push((Work){ top.t + top.d, top.d });
    }
    cout << f[n] << ' ';
    while (!heap.empty()) heap.pop();
    for (int i = 1; i <= m2; ++i)
        heap.push((Work){ B[i], B[i] });
    for (int i = n; i >= 1; --i) {
        const Work top = heap.top(); heap.pop();
        g[i] = top.t;
        heap.push((Work){ top.t + top.d, top.d });
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        ans = max(ans, f[i] + g[i]);
    }
    cout << ans << '\n';

    return 0;
}
