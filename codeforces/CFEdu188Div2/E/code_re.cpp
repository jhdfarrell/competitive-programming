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

void push_num_to_str(int num, string& str) {
    if (num > 9) {
        push_num_to_str(num / 10, str);
        str += (num % 10) + '0';
    } else {
        str += num + '0';
    }
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int T; cin >> T;
    while (T--) {
        string str;
        cin >> str;
        const int n = str.length();
        vector<int> s(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            s[i] = str[i - 1] - '0';

        if (n == 1) {
            cout << str << '\n';
            continue;
        }

        int cnt[10] = { };
        for (int k = 0; k < 10; ++k)
            cnt[k] = 0;
        int sum = 0;
        for (int i = 1; i <= n; ++i)
            ++cnt[s[i]], sum += s[i];

        stack<int> stk;
        auto use_digs = [&cnt, &stk, &sum](int num) {
            while (num > 0) {
                const int dig = num % 10;
                --cnt[dig];
                sum -= dig;
                stk.push(dig);
                if (cnt[dig] < 0)
                    return false;
                num /= 10;
            }
            return true;
        };

        auto cancel_all = [&cnt, &stk, &sum]() {
            while (!stk.empty()) {
                const int dig = stk.top();
                sum += dig;
                ++cnt[dig];
                stk.pop();
            }
        };

        auto f = [](int num) {
            int rtn = 0;
            while (num > 0) {
                rtn += num % 10;
                num /= 10;
            }
            return rtn;
        };

        int ans_f1 = 0;

        constexpr int max_f1 = 2000000;
        for (int f1 = 1; f1 <= max_f1; ++f1) {
            int cur_f = f1;
            bool valid = true;
            while (true) {
                if (!use_digs(cur_f)) {
                    valid = false;
                    break;
                }
                if (cur_f <= 9)
                    break;
                cur_f = f(cur_f);
            }

            if (!valid) {
                cancel_all();
                continue;
            }

            if (sum == f1) {
                ans_f1 = f1;
                cancel_all();
                break;
            }

            cancel_all();
        }

        assert(ans_f1);
        int cur = ans_f1;
        string ending = "";
        while (true) {
            if (!use_digs(cur))
                assert(false);
            push_num_to_str(cur, ending);
            if (cur <= 9)
                break;
            cur = f(cur);
        }

        string ans;
        for (int k = 9; k >= 0; --k) {
            while (cnt[k] > 0)
                ans += char('0' + k),
                --cnt[k];
        }

        ans += ending;
        assert(ans.length() == n);
        cout << ans << '\n';
    }

    return 0;
}