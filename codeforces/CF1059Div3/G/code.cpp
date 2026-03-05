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
        auto sqrt = [](ll x) {
            ll lt = 1LL, rt = min(x, 0x3fffffffLL);
            while (lt <= rt) {
                const ll mid = lt + rt >> 1LL;
                if (mid * mid <= x)
                    lt = mid + 1;
                else
                    rt = mid - 1;
            }
            return lt - 1;
        };

        ll n;
        cin >> n;

        if (n == 2) {
            cout << "-1\n";
        } else if (n == 3) {
            cout << "1 3\n2 3\n";
        } else if (n == 4) {
            cout << "1 2\n3 1\n4 1\n";
        } else {
            cout << "1 2\n2 3\n3 4\n";
            for (int i = 5; i <= n - 1; ++i)
                cout << i << ' ' << 2 << '\n';
            cout << 1 << ' ' << n << '\n';
        }
    }

    return 0;
}