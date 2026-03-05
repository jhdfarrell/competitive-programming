#include <iostream>
#include <algorithm>

#define TEST

using namespace std;

typedef long long ll;

constexpr int maxn = 100007;

int a[maxn];

int main() {
#ifdef TEST
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif

    int n;

    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);

    int ans_ind = 0; ll ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (!ans_ind || (ll)a[i] * (n - i + 1) > ans)
            ans = (ll)a[i] * (n - i + 1), ans_ind = i;
    }
    
    cout << ans << ' ' << a[ans_ind];

#ifndef TEST
    while (1);
#endif
    return 0;
}