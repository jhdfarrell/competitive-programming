// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int mod = 1000000007;
inline int mmod(const int x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }
inline ll mmod(const ll x) { return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod; }

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(n + 1, 0);
        struct Monster {
            int cost, reward;
        };
        vector<Monster> ms(m + 1);
        rep(i, 1, n) cin >> a[i];
        rep(i, 1, m) cin >> ms[i].cost;
        rep(i, 1, m) cin >> ms[i].reward;

        sort(ms.begin() + 1, ms.begin() + m + 1, [](auto& a, auto& b) { return a.cost < b.cost; });
        queue<int> que_rew, que_norm;
        rep(i, 1, m) {
            if (ms[i].reward)
                que_rew.push(i);
            else
                que_norm.push(i);
        }

        priority_queue<int, vector<int>, greater<int>> heap;
        rep(i, 1, n) heap.push(a[i]);

        int ans = 0;
        while (!heap.empty()) {
            const int sword = heap.top();
            heap.pop();
            if (!que_rew.empty() && ms[que_rew.front()].cost <= sword) {
                const int here = que_rew.front();
                ans += 1;
                que_rew.pop();
                heap.push(max(sword, ms[here].reward));
            } else if (!que_norm.empty() && ms[que_norm.front()].cost <= sword) {
                ans += 1;
                que_norm.pop();
            }
        }

        cout << ans << '\n';
    }

    return 0;
}