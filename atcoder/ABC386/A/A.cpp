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

constexpr int maxn = 20;

int app[maxn];
int app_app[maxn];

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int a, b, c, d;
    cin >> a >> b >> c >> d;
    ++app[a], ++app[b], ++app[c], ++app[d];
    for (int i = 0; i < maxn; ++i)
        ++app_app[app[i]];
    if (app_app[2] >= 2 || app_app[3] && app_app[1])
        cout << "Yes";
    else cout << "No";

    return 0;
}
