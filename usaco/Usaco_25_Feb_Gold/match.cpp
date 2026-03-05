#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <cassert>
#include <set>
#include <unordered_map>
#include <map>
#include <queue>
#include <vector>
using namespace std;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    while (1) {
        system("gen.exe > gen.out");
        system("B.exe < gen.out > B.out");
        system("bf.exe < gen.out > bf.out");
        if (system("fc bf.out B.out")) {
            return 1;
        }
    }

    return 0;
}