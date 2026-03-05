#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <cassert>
#include <stack>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
#define int ll
typedef pair<int, int> pii;
typedef long double ld;
#define mp make_pair

inline void massert(const bool exp) {
    if (!exp) {
        while (1);
    }
}

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}
signed main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    ll L, R; int n;
    cin >> L >> R >> n;
    vector<int> C(n + 1);
    vector<vector<int>> S(n + 1);
    rep(i, 1, n) {
        string c, s;
        cin >> c >> s;
        // if (s.length() == 1) {
        //     --n, --i;
        //     continue;
        // }
        C[i] = c[0] - 'a';
        rep(j, 0, (int)s.size() - 1)
            S[i].push_back(s[j] - 'a');
    }

    vector<vector<int>> suf(n + 2, vector<int>(26));
    rep(i, 0, 25) suf[n + 1][i] = 1;
    rev(i, n, 1) {
        suf[i][C[i]] = 0;
        rep(j, 0, (int)S[i].size() - 1)
            suf[i][C[i]] += suf[i + 1][S[i][j]];
        rep(j, 0, 25) {
            if (j == C[i]) continue;
            suf[i][j] = suf[i + 1][j];
        }
    }

    string str = "a";
    rep(i, 1, n) {
        const char c = C[i] + 'a';
        string s(S[i].size(), ' ');
        rep(j, 0, S[i].size() - 1) s[j] = char(S[i][j] + 'a');
        string nw;
        rep(j, 0, str.length() - 1) {
            if (str[j] == c) {
                nw += s;
            } else nw += str[j];
        }
        str = nw;
    }

    cout << str.substr(L - 1, R - L + 1) << '\n';

    // main();
    return 0;
}