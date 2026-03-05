// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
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
#define pb push_back
#define eb emplace_back
#define fi first
#define se second
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        struct Work {
            ll s, t;
        };
        vector<Work> works(n + 1);
        rep(i, 1, n) {
            ll s, t;
            cin >> s >> t;
            works[i].s = s, works[i].t = t;
        }
        sort(works.begin() + 1, works.begin() + n + 1, [](auto& a, auto& b) { return a.s + a.t < b.s + b.t; });

        ll tms = 0LL;
        priority_queue<ll> heap;
        rep(i, 1, n) {
            const ll s = works[i].s, t = works[i].t;
            if (tms <= s) {
                tms += t;
                heap.push(t);
            } else {
                if (!heap.empty() && heap.top() > t) {
                    tms -= heap.top();
                    heap.pop();

                    assert(tms <= s);
                    tms += t;
                    heap.push(t);
                }
            }
        }

        cout << heap.size() << '\n';
    }

    return 0;
}