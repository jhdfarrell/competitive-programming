#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <cassert>
#include <ctime>
using namespace std;
typedef long long ll;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    srand(time(NULL));
    auto gen = [](ll l, ll r) {
        return rand() % (r - l + 1) + l;
    };

    int n = gen(6, 6), m = gen(10, 15);
    cout << n << ' ' << m << '\n';
    for (int i = 1; i <= n; ++i)
        cout << gen(0, 1);
    cout << '\n';
    for (int i = 1, u, v; i <= m; ++i)
        cout << gen(1, n) << ' ' << gen(1, n) << '\n';

    return 0;
}