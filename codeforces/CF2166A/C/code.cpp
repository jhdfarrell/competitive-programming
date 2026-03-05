// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <list>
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

constexpr int mod = 1000000007;
int fstpow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = (ll)rtn * base % mod;
        base = (ll)base * base % mod, exp >>= 1;
    }
    return rtn;
}
int rev(int n) {
    return fstpow(n, mod - 2);
}
int supermod(int x) {
    return (x >= mod ? x % mod : x < 0 ? x % mod + mod : x);
}
ll supermod(ll x) {
    return (x >= mod ? x % mod : x < 0LL ? x % mod + mod : x);
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n * 5 + 1, 0);
        a[0] = a[n];
        rep(i, 1, n) cin >> a[i];
        vector<int> lst(n * 5 + 1, 0), nxt(n * 5 + 1, 0);
        rep(i, 1, n) lst[i] = i - 1, nxt[i] = i + 1;
        lst[1] = n, nxt[n] = 1;
        vector<int> del(n * 5 + 1, 0);

        priority_queue<pair<int, pair<int, int>>> que;
        rep(i, 1, n) que.push(mp((i > 1 ? -max(a[i], a[i - 1]) : -max(a[1], a[n])), mp((i == 1 ? n : i - 1), i)));
        ll ans = 0LL;
        int m = n;
        while (m < n + (n - 1)) {
            const auto p = que.top(); que.pop();
            if (del[p.se.fi] || del[p.se.se])
                continue;

            const int lstpos = lst[p.se.fi];
            const int nxtpos = nxt[p.se.se];

            nxt[lstpos] = m + 1;
            lst[nxtpos] = m + 1;
            del[p.se.fi] = del[p.se.se] = 1;

            que.push(mp(-max(a[lstpos], -p.fi), mp(lstpos, m + 1)));
            que.push(mp(-max(a[nxtpos], -p.fi), mp(m + 1, nxtpos)));

            a[m + 1] = -p.fi;
            lst[m + 1] = lstpos;
            nxt[m + 1] = nxtpos;
            m += 1;

            ans -= p.fi;
        }
        cout << ans << '\n';
    }

    return 0;
}