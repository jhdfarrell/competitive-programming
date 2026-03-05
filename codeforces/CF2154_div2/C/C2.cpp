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
#define int ll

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

constexpr int maxa = 200010;

bool not_prime[maxa];
int cnt_prime, primes[maxa], sml_prime[maxa];

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    for (int i = 2; i < maxa; ++i) {
        if (!not_prime[i]) {
            primes[++cnt_prime] = i;
            sml_prime[i] = i;
        }
        for (int j = 1; j <= cnt_prime && primes[j] * i < maxa; ++j) {
            not_prime[i * primes[j]] = true;
            sml_prime[i * primes[j]] = primes[j];
            if (!(i % primes[j]))
                break;
        }
    }

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        vector<int> b(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            cin >> b[i];

        unordered_map<int, int> exist;
        for (int i = 1; i <= n; ++i) {
            int copy = a[i];
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];
                exist[cur_sml_prime] += 1;
            }
        }

        constexpr int inf = 0x7fffffff;
        int ans = inf;

        for (int i = 1; i <= n; ++i) {
            int copy = a[i];
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];

                if (exist[cur_sml_prime] > 1) {
                    ans = min(ans, 0LL);
                }
            }

            copy = a[i] + 1;
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];

                if (exist[cur_sml_prime] > 0) {
                    ans = min(ans, b[i]);
                }
            }
        }

        int mn = b[1], mn_id = 1;
        for (int i = 2; i <= n; ++i)
            if (b[i] < mn_id)
                mn = b[i],
                mn_id = i;
        vector<int> all_primes;
        for (int i = 1; i <= n; ++i) {
            if (i == mn_id)
                continue;
            int copy = a[i];
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];
                all_primes.push_back(cur_sml_prime);
            }
        }
        for (int p : all_primes) {
            ans = min(ans, (p - a[mn_id] % p) * mn);
        }

        int fst = min(b[1], b[2]), scd = max(b[1], b[2]);
        for (int i = 3; i <= n; ++i) {
            if (b[i] < fst)
                scd = fst,
                fst = b[i];
            else if (b[i] < scd)
                scd = b[i];
        }
        ans = min(ans, fst + scd);

        cout << ans << '\n';
    }

    return 0;
}