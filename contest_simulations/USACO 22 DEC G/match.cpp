#include <iostream>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <iomanip>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define rev(i, r, l) for (int i = r; i >= l; --i)
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
typedef long double ld;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    while (true) {
        system("gen.exe > gen.out");
        cout << "generated\n";
        system("\"P3350 ZJOI 2016.exe\" < gen.out > my.out");
        cout << "my-ed\n";
        system("P3350_bf.exe < gen.out > bf.out");
        cout << "bf-ed\n";
        if (system("fc my.out bf.out")) {
            return 1;
        }
    }

    return 0;
}