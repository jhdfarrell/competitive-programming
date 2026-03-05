#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int n;
    cin >> n;
    vector<tuple<int, int, int>> ab(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> get<0>(ab[i]), get<2>(ab[i]) = i;
    for (int i = 1; i <= n; ++i)
        cin >> get<1>(ab[i]);
    sort(ab.rbegin(), --ab.rend());
    auto choose = [&ab](const int x) {
        cout << get<2>(ab[x]) << ' ';
    };
    cout << (n >> 1) + 1 << '\n';
    choose(1);
    for (int i = 2; i <= n; i += 2) {
        if (i == n || get<1>(ab[i]) >= get<1>(ab[i | 1]))
            choose(i);
        else choose(i | 1);
    }
    cout << '\n';

    return 0;
}