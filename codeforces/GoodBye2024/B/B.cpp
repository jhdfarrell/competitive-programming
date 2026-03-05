// #include <bits/stdc++.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <functional>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <cassert>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)

struct TreeArr {
    vector<int> arr;
    TreeArr(const int n) {
        arr.resize(n + 5, 0);
    }
    void add(int x, int d) {
        ++x;
        for (; x < arr.size(); x += x & -x)
            arr[x] += d;
    }
    int query(int x) {
        ++x;
        int rtn = 0;
        for (; x; x -= x & -x)
            rtn += arr[x];
        return rtn;
    }
};

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int T; cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> l(n + 1), r(n + 1);
        rep(i, 1, n) cin >> l[i] >> r[i];
        vector<int> ans(n + 1);
        vector<int> ex(n * 2 + 1, 0);
        rep(i, 1, n) {
            if (l[i] == r[i])
                ++ex[l[i]];
        }
        vector<int> diff(n * 2 + 1, 0);
        rep(i, 1, n * 2)
            if (ex[i])
                ++diff[i];
        rep(i, 2, n * 2) diff[i] += diff[i - 1];
        rep(i, 1, n) {
            if (l[i] == r[i]) {
                ans[i] = (ex[l[i]] == 1);
            } else {
                ans[i] = (diff[r[i]] - diff[l[i] - 1] < r[i] - l[i] + 1);
            }
        }
        rep(i, 1, n) cout << ans[i];
        cout << '\n';
    }

    return 0;
}
