#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cassert>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <vector>
#include <ctime>
using namespace std;

int range(int a, int b) {
    return rand() % (b - a + 1) + a;
}

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    srand(time(NULL));

    int n = range(1, 10), m = range(1, 5), q = range(1, 5);
    cout << n << ' ' << m << ' ' << q << '\n';
    for (int i = 1; i <= m; ++i) {
        int l = range(1, n);
        int r = range(l, n);
        cout << l << ' ' << r << '\n';
    }
    for (int i = 1; i <= q; ++i) {
        int l = range(1, n);
        int r = range(l, n);
        int k = range(1, r - l + 1);
        cout << l << ' ' << r << " " << k << '\n';
    }

    return 0;
}