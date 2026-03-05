#include <iostream>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <cmath>
#include <vector>
#include <cstdlib>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define per(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef long double ld;

#define gc() getchar()
template <typename T>
inline void read(T & rtn) {
    char c;
    do c = gc();
    while (c < '0' || c > '9');
    rtn = 0;
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = gc();
}

constexpr int mod = 1000000007;
constexpr int mmod(const int x) {
    return x < mod ? x >= 0 ? x : x + mod >= 0 ? x + mod : (x % mod + mod) % mod : x - mod < mod ? x - mod : x % mod;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        string avai;
        cin >> avai;
        avai = " " + avai;
        
        int cnt = 0, lim = n - 1;
        ll sum = 0LL;
        per(i, n, 2) {
            if (avai[i] == '1' && cnt + 1 <= lim)
                ++cnt, sum += i, lim = min(lim, cnt + (i - 2 >> 1));
        }
        
        cout << (1 + n) * (ll)(n) / 2 - sum << '\n';
    }

    return 0;
}