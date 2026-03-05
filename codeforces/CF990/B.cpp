#include <bits/stdc++.h>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        string str; cin >> str;
        vector<pair<int, int>> app(26);
        for (int i = 0; i < 26; ++i)
            app[i] = { 0, i };
        for (int i = 0; i < n; ++i)
            ++app[str[i] - 'a'].first;
        sort(app.begin(), app.end());
        const char mn = app[upper_bound(app.begin(), app.end(), (pair<int, int>){ 0, 25 }) - app.begin()].second;
        const char mx = app.back().second;
        str[str.find(mn + 'a')] = mx + 'a';
        cout << str << '\n';
    }

    return 0;
}