#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define SUBMIT
#endif

#ifndef SUBMIT
// #define SUBMIT
#endif

using namespace std;

typedef long long ll;

constexpr int maxn = 200007;

int cows[maxn], candies[maxn];

int main() {
#ifdef SUBMIT
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif

    int n, m;

    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> cows[i];
    for (int i = 1; i <= m; ++i)
        cin >> candies[i];
    sort(candies + 1, candies + m + 1);

    int base = 1, cur_cand = 1, cover = m;
    for (int i = 1; i <= n; ++i) {
        ll ans = cows[i];
        while (base <= cows[i]) {
            if (!cover)
                break;
            if (candies[cur_cand] > cows[i]) {
                ans += (cows[i] - base + 1) * cover;
                base = cows[i] + 1;
                break;
            } else {
                ans += (candies[cur_cand] - base + 1) * cover;
                base = candies[cur_cand] + 1;
                ++cur_cand, --cover;
            }
        }
        cout << ans << '\n';
    }

#ifndef SUBMIT
    while (1);
#endif

    return 0;
}