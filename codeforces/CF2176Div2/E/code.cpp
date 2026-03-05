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
#include <list>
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
        vector<int> a(n + 1, 0);
        rep(i, 1, n)
            cin >> a[i];
        vector<int> c(n + 1, 0);
        rep(i, 1, n)
            cin >> c[i];
        vector<int> p(n + 1, 0);
        rep(i, 1, n)
            cin >> p[i];

        list<int> id_list;
        vector<list<int>::iterator> its(n + 1);
        rep(i, 1, n) {
            id_list.push_back(i);
            its[i] = --id_list.end();
        }

        ll ans = 0LL;

        vector<ll> conts(n + 1, 0LL);
        vector<int> erased(n + 1, 0);

        vector<int> ids(n);
        vector<int> del(n + 1, 0);
        rep(i, 1, n) ids[i - 1] = i;
        sort(ids.begin(), ids.end(), [&](int i, int j) { return c[i] != c[j] ? c[i] < c[j] : a[i] < a[j]; });
        int cnt_del = 0;;
        for (int low : ids) {
            if (del[low])
                continue;

            ll cont = 0LL;

            while (*id_list.begin() != low) {
                auto lst = prev(its[low]);
                const int lst_id = *lst;
                if (a[lst_id] > a[low])
                    break;
                del[lst_id] = true;
                erased[lst_id] = low;
                ++cnt_del;
                cont += c[low];
                id_list.erase(lst);
            }

            while (id_list.back() != low) {
                auto nxt = next(its[low]);
                const int nxt_id = *nxt;
                if (a[nxt_id] > a[low])
                    break;
                del[nxt_id] = true;
                erased[nxt_id] = low;
                ++cnt_del;
                cont += c[low];
                id_list.erase(nxt);
            }

            if (cnt_del < n - 1) {
                cont += c[low];
                id_list.erase(its[low]);
                erased[low] = low;
                del[low] = true;
                ++cnt_del;
            }

            ans += cont;
            conts[low] = cont;
        }

        ll sum = ans;
        id_list.clear();
        rep(i, 1, n) {
            id_list.push_back(i);
            its[i] = --id_list.end();
            del[i] = false;
        }

        cout << ans << ' ';

        rep(id_del, 1, n) {
            const int low = p[id_del];
            if (!del[low]) {
                while (*id_list.begin() != low) {
                    auto lst = prev(its[low]);
                    const int lst_id = *lst;
                    if (a[lst_id] > a[low])
                        break;
                    del[lst_id] = true;
                    ans -= c[erased[lst_id]];
                    id_list.erase(lst);
                }

                while (id_list.back() != low) {
                    auto nxt = next(its[low]);
                    const int nxt_id = *nxt;
                    if (a[nxt_id] > a[low])
                        break;
                    del[nxt_id] = true;
                    ans -= c[erased[nxt_id]];
                    id_list.erase(nxt);
                }

                id_list.erase(its[low]);
                ans -= c[erased[low]];
            }

            cout << ans << ' ';
        }
        cout << '\n';
    }

    return 0;
}


