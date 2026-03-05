#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <cmath>

using namespace std;

typedef long long ll;

inline int fstpow(int a, int b, int p) {
    int rtn = 1;
    while (b) {
        if (b & 1)
            rtn = (ll)rtn * a % p;
        a = (ll)a * a % p;
        b >>= 1;
    }
    return rtn;
}

inline int exgcd(int a, int b, ll &x, ll &y) {
    if (!b) {
        x = 1, y = 0;
        return a;
    }
    const int rtn = exgcd(b, a % b, y, x);
    y -= x * (a / b);
    return rtn;
}

inline int f(int a, int b, int p, int mode) {
    int rtn;
    switch (mode) {
        case 1: {
            rtn = fstpow(a, b, p);
            break;
        } case 2: {
            ll x, y;
            const int gcd = exgcd(a, p, x, y);
            const int m = p / gcd;
            // cout << x << ' ' << gcd << ' ' << m << endl;
            if (b % gcd) {
                rtn = -1;
                break;
            }
            rtn = (x * (b / gcd) % m + m) % m;
            break;
        } case 3: {
            a %= p, b %= p;
            if (a == b && b == 0) {
                rtn = 1;
                break;
            }
            rtn = -1;
            unordered_map<int, int> mp;
            const int q = ceil(sqrt(p - 2));
            int cur = 1;
            for (int i = 0; i < q; ++i) {
                if (i) cur = (ll)cur * a % p;
                if (!(cur % p))
                    break;
                mp[(ll)cur * b % p] = i;
                // cout << cur << ' ' << (ll)cur * b % p << ' ' << i << '\n';
            }
            cur = 1;
            const int tms = fstpow(a, q, p);
            for (int i = 0; i <= q; ++i) {
                if(i) cur = (ll)cur * tms % p;
                // cout << "a: " << cur << ' ' << i << '\n';
                if (mp.find(cur) != mp.end())
                    rtn = ~rtn ? min(rtn, i * q - mp[cur]) : i * q - mp[cur];
                // cout << rtn << '\n';
            }
            break;
        }
    }
    return rtn;
}

int main() {
    int T, k, a, b, p, stor;
    
    cin >> T >> k;

    while (T--) {
        cin >> a >> b >> p;
        stor = f(a, b, p, k);
        if (~stor)
            cout << stor << '\n';
        else cout << "Orz, I cannot find x!\n";
    }

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}