#include <iostream>

using namespace std;

typedef long long ll;

int exgcd(ll a, ll b, ll &x, ll &y) {
    if (!b) {
        x = 1, y = 0;
        // cout << a << ' ' << b << ' ' << x << ' ' << y << endl;
        return a;
    }
    const int rtn = exgcd(b, a % b, y, x);
    y -= a / b * x;
    // cout << a << ' ' << b << ' ' << x << ' ' << y << endl;
    return rtn;
}

int main() {
    int n, a[11], b[11];
    ll m, x, y, M[11], t[11];
    
    cin >> n;
    
    m = 1;
    for (int i = 1; i <= n; ++i)
        M[i] = 1;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> b[i];
        m *= a[i];
    }

    for (int i = 1; i <= n; ++i) {
        M[i] = m / a[i];
        exgcd(M[i], a[i], x, y);
        t[i] = x;
        // cout << t[i] << endl;
    }

    ll ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + b[i] * M[i] % m * t[i]) % m;
    
    cout << (ans + m) % m;

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}