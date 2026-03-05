#include <iostream>

#define reg register

using namespace std;

typedef long long ll;

constexpr int maxn = 100002;
constexpr char minrd = '0';
constexpr char maxrd = '9';
int L[maxn], R[maxn];
ll W[maxn];

template <typename T>
inline T read() {
    reg T rtn = 0;
    reg char c = getchar();
    for (; c < minrd || c > maxrd; c = getchar());
    for (; c >= minrd && c <= maxrd; c = getchar())
        rtn = rtn * 10 + c - 48;
    return rtn;
}

int main() {
    // cur_l determines how many cars parked on the left, vice versa
    reg int n, i, lft;
    reg ll ans;

    n = read<int>();
    ans = 0;
    for (i = 1; i <= n; ++i) {
        W[i] = read<ll>();
        ans += W[i];
    }
    for (i = 1; i <= n; ++i)
        L[i] = read<int>();
    for (i = 1; i <= n; ++i)
        R[i] = read<int>();
    
    lft = n;
    for (i = 1; i <= n; ++i) {
        if (L[i] >= R[i]) {
            // park on the right
            ans -= (ll)L[i] * (ll)--lft;
        } else {
            // park on the left
            ans -= (ll)R[i] * (ll)--lft;
        }
    }

    cout << ans;

#ifndef ONLINE_JUDGE
    main();
#endif

    return 0;
}