#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int n, m;
    cin >> n >> m;
    vector<int> st, ed;
    st.push_back(m), ed.push_back(0);
    long long ans = 0LL;
    for (int i = 0, a, b; i < n; ++i)
        cin >> a >> b,
        ans += abs(a - b),
        st.push_back(a),
        ed.push_back(b);
    sort(st.begin(), st.end());
    sort(ed.begin(), ed.end());
    for (int i = 0; i <= n; ++i)
        ans += abs(st[i] - ed[i]);
    cout << ans << '\n';

    return 0;
}
