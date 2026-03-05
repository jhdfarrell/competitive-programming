#include <ctime>
#include <algorithm>
#include <cstdio>
#include <cassert>
#include <vector>
#include <string>
#include <cstring>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <unordered_map>
#include <cstdlib>
#include <iomanip>
#include <iostream>
using namespace std;
typedef long long ll;
// #define int ll
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define fi first
#define se second
constexpr int inf_int = 0x3fffffff;
constexpr ll inf_ll = 0x3fffffffffffffffLL;

constexpr int maxn = 100010;
int n, a[maxn];

ll dp1[2][maxn];

int main() {
    srand(time(NULL));
    auto gen = [](int l, int r) {
        return rand() % (r - l + 1) + l;
    };
    int n;
    n = gen(1, 1000);
    constexpr int maxp = 1000000000;
    // n = gen(1, 10);
    // constexpr int maxp = 10;
    cout << n << '\n';
    rep(i, 1, n)
        if (gen(1, 2) == 1)
            cout << gen(1, maxp) << ' ';
        else
            cout << "0 ";
    cout << '\n';

    return 0;
}
