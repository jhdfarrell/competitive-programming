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
#define rep(i, l, r) for (int (i) = (l); (i) <= (r); ++(i))
#define per(i, r, l) for (int (i) = (r); (i) >= (l); --(i))

signed main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
#endif

    while (true) {
        system("gen.exe > gen.txt");
        system("code.exe < gen.txt > code.txt");
        system("other.exe < gen.txt > other.txt");
        if (system("fc code.txt other.txt")) {
            return 1;
        }
        return 1;
    }

    return 0;
}