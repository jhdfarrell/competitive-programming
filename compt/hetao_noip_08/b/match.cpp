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

constexpr int maxn = 110 * 2, maxa = 60 * 2;

int n;
int a[maxn];

int gcd(int a, int b) {
    return !b ? a : gcd(b, a % b);
}

int ans = inf_int;
int b[maxn];
void dfs(int id, int cur) {
    if (cur >= ans)
        return;
    if (id == n + 1) {
        ans = cur;
        return;
    }
    for (int i = 1; i <= 65; ++i) {
        const int cont = abs(i - a[id]);
        bool flag = false;
        for (int j = 1; j < id; ++j)
            if (gcd(b[j], i) > 1)
                flag = true;
        if (flag)
            continue;
        b[id] = i;
        dfs(id + 1, cur + cont);
    }
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    while (true) {
        system("./gen > gen.out");
        system("./b < gen.out > my.out");
        system("./bf < gen.out > bf.out");
        if (system("diff -w my.out bf.out"))
            return 1;
    }

    return 0;
}
