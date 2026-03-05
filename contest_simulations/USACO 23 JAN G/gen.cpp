#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}
int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    srand(time(NULL));
    auto range = [](int l, int r) {
        return rand() % (r - l + 1) + l;
    };
    int n = range(30, 40);
    vector<int> C(n + 1);
    vector<vector<int>> S(n + 1);
    int sum = 0;
    rep(i, 1, n) {
        int k = range(1, 20);
        C[i] = range(0, 25);
        if (rand() % 5 == 0 || i == 1) C[i] = 0;
        if (C[i] == 0) k = 30;
        rep(j, 0, k - 1) S[i].push_back(range(0, 25));
        sum += k - 1;
    }
    int l = range(1, 30), r = range(l, 30);
    cout << l << ' ' << r << ' ' << n << '\n';
    rep(i, 1, n) {
        cout << char(C[i] + 'a') << ' ';
        rep(j, 0, S[i].size() - 1) cout << char(S[i][j] + 'a');
        cout << '\n';
    }

    return 0;
}