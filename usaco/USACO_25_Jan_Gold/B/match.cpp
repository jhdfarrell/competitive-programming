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
using namespace std;
typedef long long ll;

int main() {
    #ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    #endif

    while (true) {
        system("gen.exe > gen.out");
        system("B.exe < gen.out > B.out");
        system("bf.exe < gen.out > bf.out");
        if (system("fc B.out bf.out")) {
            return 1;
        }
    }

    return 0;
}