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

constexpr int inf = 0x3f3f3f3f;

int main() {
    #ifdef online_judge
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int t; cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        rep(i, 1, n) cin >> a[i];
        vector<int> suf(n + 2, 0);
        int mx = -inf, mn = inf, cnt = 0, ans = 0;
        for (int i = n; i >= 1; --i) {
            mx = max(mx, a[i]);
            mn = min(mn, a[i]);
            if (a[i] > mx - mn && a[i] < mn + mn) {
                if (++cnt == 2) {
                    ans = 1;
                    break;
                }
            } else {
                mx = -inf, mn = inf, cnt = 0;
            }
        }
        if (ans) cout << "yes\n";
        else cout << "no\n";
    }

    return 0;
}
