#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n; ull m;
    cin >> n >> m;
    vector<pair<ull, int>> houses(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> houses[i].first >> houses[i].second;
    sort(++houses.begin(), houses.end());

    priority_queue<int> heap;
    int ans = 0;
    ull sum = 0LL, pos = 0LL;
    for (int i = 1; i <= n; ++i) {
        sum += houses[i].first - pos;
        pos = houses[i].first;
        heap.push(houses[i].second), sum += houses[i].second;
        while (sum > m && !heap.empty()) {
            sum -= heap.top();
            heap.pop();
        }
        if (sum > m) break;
        ans = max(ans, (int)heap.size());
    }
    cout << ans << '\n';

    return 0;
}