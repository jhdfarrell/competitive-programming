// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <functional>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <cassert>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

struct TreeArr {
    vector<int> arr;
    TreeArr(int n) {
        arr = vector<int>(n + 1, 0);
    }
    constexpr int lowbit(int x) { return x & -x; }
    void add(int i, int x) {
        for (; i < arr.size(); i += lowbit(i)) {
            arr[i] += x;
        }
    }
    int query(int i) {
        int sum = 0;
        for (; i >= 1; i -= lowbit(i)) {
            sum += arr[i];
        }
        return sum;
    }
};

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n, 0);
        rep(i, 0, n - 1) cin >> a[i];

        int ans = 0, num_leq = 0, num_ge = 0;

        int suf_since = 0;
        per(i, n - 1, 0) {
            if (a[i] <= k) ++num_leq;
            else ++num_ge;
            if (num_leq >= num_ge) {
                suf_since = i;
                break;
            }
        }

        num_leq = num_ge = 0;
        rep(i, 0, suf_since - 2) {
            if (a[i] <= k) ++num_leq;
            else ++num_ge;
            if (num_leq >= num_ge) {
                ans = 1;
                break;
            }
        }

        if (ans == 0) {
            auto iter_by_mid = [n, k, &a, &ans, &num_leq, &num_ge]() {
                num_leq = num_ge = 0;
                TreeArr tree(n + 1);
                rep(i, 0, n - 2) {
                    if (a[i] <= k) ++num_leq;
                    else ++num_ge;
                    if (tree.query(num_leq - num_ge + 1) > 0) {
                        ans = 1;
                        break;
                    }
                    if (num_leq >= num_ge) {
                        tree.add(num_leq - num_ge + 1, 1);
                    }
                }
            };
            iter_by_mid();
            reverse(a.begin(), a.end());
            iter_by_mid();
        }

        cout << (ans ? "yes" : "no") << '\n';
    }

    return 0;
}
