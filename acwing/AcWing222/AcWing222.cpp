#include <iostream>
#include <algorithm>
#include <tuple>
#define int ll

typedef long long ll;

using namespace std;

constexpr int maxn = 2000000007;

int gcd(const int a, const int b, const bool top_layer = true) {
    if (top_layer)
        return gcd(max(abs(a), abs(b)), min(abs(a), abs(b)), false);
    if (!b)
        return a;
    return gcd(b, a % b, false);
}

tuple<int, int> exeu(const int a, const int b, const bool top_layer = true) {
    if (top_layer && abs(a) < abs(b)) {
        auto rtn = exeu(b, a, false);
        return { get<1>(rtn), get<0>(rtn) };
    }
    if (!b)
        return { a > 0 ? 1 : -1, 0 };
    auto rtn = exeu(b, a % b, false);
    return { get<1>(rtn), get<0>(rtn) - get<1>(rtn) * (a / b) };
}

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif
    
    int x, y, m, n, L;

    cin >> x >> y >> m >> n >> L;
    if (!((x - y) % gcd(m - n, L))) {
        tuple<int, int> tup = exeu(m - n, -L);
        const int t = ((y - x) / (gcd(m - n, L)));
        const int orig = get<0>(tup) * t;
        const int unita = L / gcd(m - n, L);
        cout << (orig % unita + unita) % unita;
    } else puts("Impossible");
    
#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}