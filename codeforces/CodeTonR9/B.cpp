#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// #define ONLINE_JUDGE
int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    #endif
    
    int T; cin >> T;
    while (T--) {
        string str;
        cin >> str;
        const int n = str.length();
        str = " " + str;
        bool ans = false;
        vector<int> app[26];
        for (int i = 0; i < 26; ++i) app[i].clear();
        for (int i = 1; i <= n; ++i)
            app[str[i] - 'a'].push_back(i);
        for (int i = 3; i <= n; ++i)
            if (str[i - 2] != str[i - 1] && str[i - 1] != str[i] && str[i - 2] != str[i]) {
                cout << str.substr(i - 2, 3) << '\n';
                // cout << "1\n";
                ans = true;
                break;
            }
        if (ans) continue;
        for (int i = 0; i < 26 && !ans; ++i)
            for (int j = 0; j < int(app[i].size() - 1); ++j)
                if ((app[i][j + 1] - app[i][j]) == 1) {
                    cout << str.substr(app[i][j], 2) << '\n';
                    // cout << "1\n";
                    ans = true;
                    break;
                }
        if (ans) continue;
        cout << "-1\n";
    }

    #ifndef ONLINE_JUDGE
    while (true);
    #endif
    return 0;
}