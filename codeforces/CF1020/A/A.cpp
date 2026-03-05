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

constexpr int inf = 0x3f3f3f3f;

int main() {
    #ifdef online_judge
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int t; cin >> t;
    while (t--) {
        int n;
        cin >> n;
        string str;
        cin >> str;
        int cnt = 0;
        rep(i, 0, n - 1) {
            cnt += (str[i] == '1' ? n - 1 : 1);
        }
        cout << cnt << '\n';
    }

    return 0;
}
