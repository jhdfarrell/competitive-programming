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

constexpr int maxn = 1000010;

int n;
int a[maxn];

int ans = 0;

void dfs(const vector<int>& b, int cur = 0) {
    if (b.size() - 1 < 3)
        ans = max(ans, cur);
    else {
        for (int i = 1; i < b.size() - 2; ++i) {
            vector<int> nxt_b(1, 0);
            rep(j, 1, i - 2) nxt_b.push_back(b[j]);
            const int min_abc = min(min(b[i], b[i + 1]), b[i + 2]);
            if (i - 1 >= 1)
                nxt_b.push_back(min(min_abc, b[i - 1]));
            if (i + 3 < b.size())
                nxt_b.push_back(min(min_abc, b[i + 3]));
            rep(j, i + 4, b.size() - 1) nxt_b.push_back(b[j]);
            assert(nxt_b.size() - 1 == b.size() - 3 - 1);
            dfs(nxt_b, cur + b[i + 1]);
        }
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    cin >> n; rep(i, 1, n) cin >> a[i];

    vector<int> b(n + 1, 0);
    rep(i, 1, n) b[i] = a[i];
    dfs(b);
    cout << ans << '\n';

    return 0;
}