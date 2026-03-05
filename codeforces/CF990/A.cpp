#include <bits/stdc++.h>
using namespace std;

constexpr int maxchart = 200010;
int chart[maxchart];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    chart[1] = 1;
    int cnt_chart, j;
    for (cnt_chart = 2, j = 8; cnt_chart < maxchart; ++cnt_chart, j += 8) {
        if ((long long)chart[cnt_chart - 1] + j >= 0x3f3f3f3f)
            break;
        chart[cnt_chart] = chart[cnt_chart - 1] + j;
    }
    --cnt_chart;
    while (T--) {
        int n; cin >> n;
        int cur = 0, ans = 0;
        for (int i = 1, a; i <= n; ++i) {
            cin >> a;
            cur += a;
            const int id = lower_bound(chart + 1, chart + cnt_chart + 1, cur) - chart;
            if (chart[id] == cur) ++ans;
        }
        cout << ans << '\n';
    }

    return 0;
}