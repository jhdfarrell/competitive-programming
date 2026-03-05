#include <iostream>
#define TEST
// #define DEBUG

using namespace std;

typedef long long ll;

constexpr int maxn = 200007;

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    int n;
    ll ans_p = 0, ans_n = 0, inf = 0, a;

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a;
        a += inf;
        if (a > 0) inf -= a, ans_n += a;
        else inf -= a, ans_p -= a;
        inf = inf + ans_p - ans_n;
    }

    cout << ans_p + ans_n;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}