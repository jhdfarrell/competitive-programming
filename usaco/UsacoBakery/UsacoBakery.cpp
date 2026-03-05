#include <iostream>
#include <algorithm>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

typedef long long ll;

using namespace std;

constexpr int maxn = 105;

int n, tc, tm, a[maxn], b[maxn];
ll c[maxn];

void input() {
    cin >> n >> tc >> tm;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i];
}

bool check(const int tcm) {
    ll low_bound = max(tcm - tm, 1), up_bound = min(tcm - 1, tc);
    for (int i = 1; i <= n; ++i) {
        const ll k = (c[i] - (ll)b[i] * tcm);
        if (a[i] > b[i])
            up_bound = min(k / (a[i] - b[i]), (ll)up_bound);
        else if (a[i] < b[i])
            low_bound = max((-k + b[i] - a[i] - 1) / (b[i] - a[i]), (ll)low_bound);
        else if (k < 0)
            return false;
    }
    return up_bound >= low_bound;
}

void solve() {
    int lt = 2, rt = tc + tm, mid;
    while (lt <= rt) {
        mid = (ll)lt + rt >> 1;
        if (check(mid))
            lt = mid + 1;
        else rt = mid - 1;
    }
    cout << tc + tm - lt + 1 << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T; cin >> T;
    while (T--) {
        input();
        solve();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}