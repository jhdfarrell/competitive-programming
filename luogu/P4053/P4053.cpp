#include <iostream>
#include <algorithm>
#include <cstring>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
#define int ll

signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n; cin >> n;
    vector<pair<int, int>> builds(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> builds[i].second >> builds[i].first;
    sort(++builds.begin(), builds.end());
    priority_queue<int> draws;
    int ans = 0, cur = 0, mx = 0;
    auto withdraw = [&draws, &ans, &cur]() {
        cur -= draws.top(), draws.pop(), --ans;
    };
    auto fix = [&draws, &builds, &cur, &ans, &mx](const int i) {
        draws.push(builds[i].second);
        cur += builds[i].second, ++ans;
        mx = max(mx, ans);
    };
    for (int i = 1; i <= n; ++i) {
        if (cur + builds[i].second <= builds[i].first)
            fix(i);
        else {
            while (cur + builds[i].second > builds[i].first && !draws.empty() && draws.top() > builds[i].second)
                withdraw();
            if (cur + builds[i].second <= builds[i].first)
                fix(i);
        }
    }
    cout << mx << '\n';

    return 0;
}