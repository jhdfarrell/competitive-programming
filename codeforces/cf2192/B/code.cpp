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
    while (T--) {
        int n;
        cin >> n;
        string s;
        cin >> s;
        s = " " + s;

        int cnt_odd = 0, cnt_even = 0;
        for (int i = 1; i <= n; ++i) {
            if (s[i] == '1')
                ++cnt_even;
            else
                ++cnt_odd;
        }

        if (cnt_odd & 1) {
            vector<int> outs;
            for (int i = 1; i <= n; ++i)
                if (s[i] == '0')
                    outs.push_back(i);

            if (outs.size() == 0) {
                cout << "0\n";
                continue;
            }

            cout << outs.size() << '\n';
            for (int x : outs)
                cout << x << ' ';
            cout << '\n';
        } else if (!(cnt_even & 1)) {
            vector<int> outs;
            for (int i = 1; i <= n; ++i)
                if (s[i] == '1')
                    outs.push_back(i);

            if (outs.size() == 0) {
                cout << "0\n";
                continue;
            }

            cout << outs.size() << '\n';
            for (int x : outs)
                cout << x << ' ';
            cout << '\n';
        } else {
            cout << "-1\n";
        }
    }

    return 0;
}