// #include <bits/stdc++.h>
#include <algorithm>
#include <functional>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdio>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cstring>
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

int gcd(int a, int b) {
    return !b ? a : gcd(b, a % b);
}

inline void read(int& rtn) {
    char c = getchar();
    while (c < '0' || c > '9')
        c = getchar();
    rtn = 0;
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0',
        c = getchar();
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T;
    // cin >> T;
    read(T);
    while (T--) {
        int n, k;
        // cin >> n >> k;
        read(n);
        read(k);
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            // cin >> a[i];
            read(a[i]);
        const int m = n + k;

        vector<int> vis(n + 1, 0), on_ring(n + 1, 0);
        vector<int> in_stk(n + 1, 0);
        stack<int> stk;

        auto find_ring = [n, a, &stk, &in_stk, &vis, &on_ring](int S, int& ln) -> void {
            int x = S;
            while (true) {
                if (vis[x] && !in_stk[x]) {
                    break;
                } else if (in_stk[x]) {
                    while (true) {
                        const int tp = stk.top();
                        ++ln;
                        on_ring[tp] = true;
                        in_stk[tp] = false;
                        stk.pop();
                        if (tp == x)
                            break;
                    }
                    break;
                } else {
                    vis[x] = true;
                    stk.push(x);
                    in_stk[x] = true;
                    x = a[x];
                }
            }

            while (!stk.empty()) {
                const int tp = stk.top();
                in_stk[tp] = false;
                stk.pop();
            }
        };

        // cerr << "\nnew datapoint\n";

        vector<int> cnt(n + 1, 0);
        rep(i, 1, n) {
            if (!vis[i]) {
                int ln = 0;
                find_ring(i, ln);
                cnt[ln] += 1;
                // cerr << "ring: " << ln << '\n';
            }
        }

        bool valid = true;

        rep(i, 1, n) {
            if (!on_ring[a[i]]) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "No\n";
            continue;
        }

        vector<int> sml(n + 1, n + 1);
        rep(L, 1, n) {
            const int g = gcd(L, m);
            sml[L / g] = min(sml[L / g], g);
        }

        rep(l, 1, n) {
            const int k = cnt[l];
            if (k == 0)
                continue;

            const int smallest = sml[l];
            if (k % smallest) {
                valid = false;
                break;
            }
        }

        if (valid)
            cout << "Yes\n";
        else
            cout << "No\n";
    }

    return 0;
}









