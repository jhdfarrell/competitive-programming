#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE/
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    #endif

    int n; cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> a[i], a[i] += i;
    sort(a.begin(), a.end());
    for (int i = 1; i <= n; ++i) {
        a[i] -= i;
        if (a[i] < a[i - 1]) {
            cout << ":(\n";
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << ' ';
    cout << '\n';

    return 0;
}