// #include <bits/stdc++.h>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <functional>
#include <cstdlib>
#include <cmath>
#include <cassert>
#include <stack>
#include <queue>
using namespace std;
typedef long long ll;
// #define int ll
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define veci vector<int>

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    int cnt = 0;
    while (true) {
        system("./gen > gen.txt");
        system("./code < gen.txt > code.txt");
        system("./other < gen.txt > other.txt");
        if (system("diff -w code.txt other.txt")) {
            return 1;
        }
        cerr << ++cnt << "\n";
    }

    return 0;
}