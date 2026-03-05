#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

#define ONLINE_JUDGE
int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    srand(time(0));
    auto range = [](ll l, ll r) {
        return ((ll)rand() * rand() + rand()) % (r - l + 1) + l;
    };
    // int n = range(1, 100), m = range(1, 100);
    int n = range(1, 50), m = 2000 / n;
    cout << n << ' ' << m << '\n';
    rep(i, 1, n) {
        rep(i, 1, m - 1) cout << range(1, 10000) << ' ';
        cout << '\n';
    }
    rep(i, 1, n - 1) {
        rep(i, 1, m) cout << range(1, 10000) << ' ';
        cout << '\n';
    }
    int q = 2000;
    cout << q << '\n';
    rep(i, 1, q) {
        const int x1 = range(1, n), y1 = range(1, m);
        const int x2 = range(1, n), y2 = range(1, m);
        cout << x1 << ' ' << y1 << ' ' << x2 << ' ' << y2 << '\n';
    }

    return 0;
}