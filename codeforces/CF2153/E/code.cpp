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

inline void massert(const bool exp) {
    if (!exp) {
#ifndef ONLINE_JUDGE
        while (1);
#endif
        return;
    }
}

constexpr int mod = 1000000007;
inline int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

constexpr int maxn = 10000010;

int cnt_prime = 0, primes[maxn];
int prime_id[maxn], lst_prime[maxn], sml_prime[maxn];

void linear_search() {
    for (int i = 2; i < maxn; ++i) {
        lst_prime[i] = primes[cnt_prime];
        if (!prime_id[i]) {
            primes[++cnt_prime] = i;
            sml_prime[i] = primes[cnt_prime];
        } else {
            prime_id[i] = 0;
        }

        for (int j = 1; j <= cnt_prime && (ll)i * primes[j] < maxn; ++j) {
            prime_id[i * primes[j]] = -1;
            sml_prime[i * primes[j]] = primes[j];
            if (!(i % primes[j]))
                break;
        }
    }
}

int fstpow(ll base, int exp) {
    constexpr int inf = 0x3fffffff;
    ll rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn = rtn * base;
        base = base * base, exp >>= 1;
        if (rtn >= inf || base > inf)
            return inf;
    }
    return rtn;
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    linear_search();

    int T; cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;

        auto vpxf = [](int p, int x) {
            ll sum = 0LL;
            ll cur_prod = 1LL;
            for (int j = 1; ; ++j) {
                cur_prod *= p;
                sum += x / cur_prod;
                if (x / cur_prod < 1)
                    break;
            }
            return sum;
        };

        ll ans = 0LL;

        vector<int> ps;

        const int lower_bound = (prime_id[n] ? n : lst_prime[n]);
        for (int x = n; x >= lower_bound; --x) {
            if (x < n) {
                ll round_ans = 0x7fffffffffffffffLL;
                for (int p : ps) {
                    const ll vpxf_cur = vpxf(p, x);
                    const ll vpxf_n = vpxf(p, n);
                    ll p_copy = p;
                    for (int i = 1; p_copy <= m; ++i) {
                        const ll vpxf_cur_div = vpxf_cur / i;
                        const ll vpxf_n_div = vpxf_n / i;
                        if (vpxf_cur_div < vpxf_n_div) {
                            round_ans = min(round_ans, vpxf_cur_div);
                        }
                        p_copy = p_copy * p;
                    }
                }

                ans += round_ans;
            }

            int y = x;
            while (y > 1) {
                const int cp = sml_prime[y];
                ps.push_back(cp);
                while (y % cp == 0)
                    y /= cp;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}