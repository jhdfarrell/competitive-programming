#include <iostream>
#include <cstdio>
#include <vector>
#include <stack>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 200010, mod = 1000000007;

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        auto fstPow2 = [](int exp) {
            int rtn = 1, base = 2;
            while (exp) {
                if (exp & 1)
                    rtn = (ll)rtn * base % mod, base = (ll)base * base % mod, exp >>= 1;
                else base = (ll)base * base % mod, exp >>= 1;
            }
            return rtn;
        };
        int n; cin >> n;
        stack<pair<int, int>> stk;
        ll sum = 0LL;
        for (int i = 1; i <= n; ++i) {
            int q, p;
            cin >> q;
            p = 0;
            while (!(q & 1))
                q >>= 1, ++p;
            while (!stk.empty() && (p >= 30 || stk.top().first <= (ll)q << p))
                sum = (sum - (ll)stk.top().first * fstPow2(stk.top().second) + stk.top().first) % mod,
                p += stk.top().second, stk.pop();
            sum = (sum + (ll)q * fstPow2(p)) % mod + mod;
            stk.push({ q, p });
            cout << sum % mod << ' ';
        }
        cout << '\n';
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}