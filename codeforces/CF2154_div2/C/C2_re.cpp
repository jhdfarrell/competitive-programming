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

constexpr int maxa = 400010;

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
        // vector<int> a(n + 1, 0);
        // for (int i = 1; i <= n; ++i)
        //     cin >> a[i];
        // vector<int> b(n + 1, 0);
        // for (int i = 1; i <= n; ++i)
        //     cin >> b[i];
        vector<pair<int, int>> ab(n + 1, make_pair(0, 0));
        for (int i = 1; i <= n; ++i)
            cin >> ab[i].first;
        for (int i = 1; i <= n; ++i)
            cin >> ab[i].second;

        sort(ab.begin() + 1, ab.end(), [](pair<int, int> a, pair<int, int> b) { return a.second != b.second ? a.second < b.second : a.first < b.first; });

        unordered_map<int, int> exist;
        for (int i = 1; i <= n; ++i) {
            int copy = ab[i].first;
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];
                exist[cur_sml_prime] += 1;
            }
        }

        int ans = ab[1].second + ab[2].second;

        for (int i = 1; i <= n; ++i) {
            int copy = ab[i].first;
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];

                if (exist[cur_sml_prime] > 1) {
                    ans = min(ans, 0LL);
                }
            }

            copy = ab[i].first + 1;
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];

                if (exist[cur_sml_prime] > 0) {
                    ans = min(ans, ab[i].second);
                }
            }
        }

        vector<int> all_primes;
        for (int i = 2; i <= n; ++i) {
            int copy = ab[i].first;
            while (copy > 1) {
                const int cur_sml_prime = sml_prime[copy];
                while (copy % cur_sml_prime == 0)
                    copy /= sml_prime[copy];
                all_primes.push_back(cur_sml_prime);
            }
        }
        for (int p : all_primes) {
            ans = min(ans, ab[1].second * (p - ab[1].first % p));
        }

        cout << ans << '\n';
    }

    return 0;
}