#include <iostream>
#include <algorithm>
#include <queue>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200000, ext = 10;

pair<int, int> arr_cows[maxn + ext];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif
    
    // type in your program here
    int n, m, k;
    ll ans = 0;

    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> arr_cows[i].first >> arr_cows[i].second;
    sort(arr_cows + 1, arr_cows + n + 1);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> queue_towers;
    queue_towers.push({ -0x7fffffff, m });
    for (int i = 1, num, weight; i <= n; ++i) {
        weight = arr_cows[i].first, num = arr_cows[i].second;

        int sum_new_num = 0;
        while (num && !queue_towers.empty()) {
            int top_weight = queue_towers.top().first, top_num = queue_towers.top().second;
            if (top_weight + k > weight)
                break;
            queue_towers.pop();
            
            if (debug)
                cout << weight << ',' << num << ' ' << top_weight << ',' << top_num << '\n';
            
            const int new_num = min(top_num, num);
            sum_new_num += new_num;
            ans += new_num, num -= new_num;

            if (top_num - new_num)
                queue_towers.push({ top_weight, top_num - new_num });
        }
        queue_towers.push({ weight, sum_new_num });
    }
    cout << ans << '\n';

    #ifndef TEST
    while (true);
    #endif

    return 0;
}