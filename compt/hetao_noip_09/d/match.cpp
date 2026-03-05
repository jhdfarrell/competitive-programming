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
    int cnt = 0;
    while (true) {
        system("./gen > gen.out");
        system("./d < gen.out > my.out");
        system("./bf < gen.out > bf.out");
        if (system("diff -w my.out bf.out")) {
            cerr << "error\n";
            return 1;
        } else {
            cerr << ++cnt << '\n';
        }
    }

    return 0;
}
