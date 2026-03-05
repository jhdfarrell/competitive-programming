#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <stack>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

template <typename T>
inline void umin(T & rtn, const T val) {
    if (val < rtn) rtn = val;
}
int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    while (true) {
        system("gen.exe > gen.out");
        system("FindAndReplace.exe < gen.out > my.out");
        system("bf.exe < gen.out > bf.out");
        if (system("fc bf.out my.out")) {
            return 1;
        }
    }

    return 0;
}