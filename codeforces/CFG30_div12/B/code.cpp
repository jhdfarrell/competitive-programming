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
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        rep(i, 1, n) cin >> a[i];

        int e_1 = 0, e_2 = 0;
        rep(i, 1, n) {
            if (a[i] & 1)
                continue;
            if (e_1) {
                e_2 = a[i];
                break;
            } else {
                e_1 = a[i];
            }
        }
        if (e_1 && e_2) {
            cout << e_1 << ' ' << e_2 << '\n';
            continue;
        }

        if (n <= 40) {
            bool found = false;
            rep(r, 1, n) {
                if (found) break;
                rep(l, 1, r - 1) {
                    if (!(a[r] % a[l] & 1)) {
                        cout << a[l] << ' ' << a[r] << '\n';
                        found = true;
                        break;
                    }
                }
            }
            if (!found) {
                cout << "-1\n";
            }
        } else {
            bool found = false;
            rep(i, 2, n) {
                if (!(a[i] % a[i - 1] & 1)) {
                    cout << a[i - 1] << ' ' << a[i] << '\n';
                    found = true;
                    break;
                }
            }
            assert(found);
        }
    }

    return 0;
}