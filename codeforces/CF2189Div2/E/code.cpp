// #include <bits/stdc++.h>
#include <algorithm>
#include <cstring>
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
// #define mp make_pair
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
    int t = 0;
    while (T--) {
        if (++t == 35) {
            cerr << "35\n";
        }

        int n;
        cin >> n;
        string s;
        cin >> s;
        s = " " + s;

        vector<int> pres(n + 1, 0);
        rep(i, 1, n)
            pres[i] = pres[i - 1] + (s[i] == '1' ? 1 : -1);
        const int tot_lft = pres[n];

        if (s == " 1") {
            cout << 0 << '\n';
            continue;
        } if (tot_lft >= 0) {
            cout << n << '\n';
            continue;
        } else if (tot_lft == -n) {
            cout << "-1\n";
            continue;
        }

        vector<int> pre_elim(n + 1, 0);
        int mx = 0;
        rep(i, 1, n) {
            mx = max(mx, pres[i]);
            pre_elim[i] = pres[i] - mx;
        }

        vector<int> suf_elim(n + 2, 0);
        mx = 0;
        per(i, n, 1) {
            mx = max(mx, pres[n] - pres[i - 1]);
            suf_elim[i] = pres[n] - pres[i - 1] - mx;
        }

        bool done_2 = (tot_lft + 1 >= 0);
        rep(i, 2, n + 1) {
            if (i != n + 1 && s[i] == '0')
                continue;
            if (tot_lft - pre_elim[i - 1] - 1 >= 0) {
                done_2 = true;
                break;
            }
        }

        bool done_3 = false;
        rep(i, 2, n) {
            if (s[i - 1] == '1' && s[i] == '1')
                done_3 = true;
        }
        rep(i, 2, n - 1) {
            if (s[i] == '0')
                continue;
            if (tot_lft - min(pre_elim[i - 1] + 1, -1) - min(suf_elim[i + 1] + 1, -1) >= 0) {
                done_3 = true;
                break;
            }
        }

        if (done_2) {
            cout << n + 1 << '\n';
        } else if (done_3) {
            cout << n + 2 << '\n';
        } else {
            cout << n + 3 << '\n';
        }
    }

    return 0;
}

/* in

1000

4
0100

*/


/* out

6

*/


