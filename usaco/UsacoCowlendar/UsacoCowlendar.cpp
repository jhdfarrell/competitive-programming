#include <iostream>
#include <algorithm>
#include <cmath>
#include <set>

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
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

constexpr int maxn = 10010, maxm = 1000010;

int N;
ll a[maxn];

void input() {
    cin >> N;
    for (int i = 1; i <= N; ++i)
        cin >> a[i];
    
    sort(a + 1, a + N + 1);
    N = unique(a + 1, a + N + 1) - a - 1;
}

int n_spec = 0;
ll specs[maxm];
void addDiffFac(const ll num) {
    const ll sqrt_num = sqrt(num);
    for (ll i = 1; i <= sqrt_num; ++i) {
        if (num % i) continue;
        specs[++n_spec] = i;
        specs[++n_spec] = num / i;
    }
}
void addDiffFacs() {
    addDiffFac(abs(a[1] - a[2]));
    addDiffFac(abs(a[1] - a[3]));
    addDiffFac(abs(a[1] - a[4]));
    addDiffFac(abs(a[2] - a[3]));
    addDiffFac(abs(a[2] - a[4]));
    addDiffFac(abs(a[3] - a[4]));

    sort(specs + 1, specs + n_spec + 1);
    n_spec = unique(specs + 1, specs + n_spec + 1) - specs - 1;
}

bool check(const ll l) {
    set<ll> st;
    for (int i = 1, acc = 0; i <= N; ++i) {
        const ll tmp = a[i] % l;
        st.insert(tmp);
        if (st.size() > 3)
            return false;
    }
    return true;
}

void solve() {
    const ll up_bound = a[1] >> 2LL;
    ll ans = 0;
    for (int i = 1; i <= n_spec; ++i) {
        if (specs[i] > up_bound)
            break;
        if (check(specs[i]))
            ans += specs[i];
    }
    cout << ans << '\n';
}

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    input();
    if (N < 4) {
        cout << ((1LL + (a[1] >> 2LL)) * (a[1] >> 2LL) >> 1LL) << '\n';
    } else {
        addDiffFacs();
        solve();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}