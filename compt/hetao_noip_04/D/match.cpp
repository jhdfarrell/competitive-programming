#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>
#include <vector>
#include <string>
#include <cstring>
#include <set>
#include <map>
#include <unordered_map>
#include <iomanip>
#include <algorithm>
using namespace std;
typedef long long ll;
// #define int ll
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define mp make_pair
#define fi first
#define se second

int main() {
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	// freopen(".in", "r", stdin); freopen(".out", "w", stdout);
	// freopen(".in", "r", stdin); freopen(".out", "w", stdout);

	int T = 0;
	while (true) {
		++T;
		cout << T << '\n';
		system("./gen > gen.out");
		system("./bf < gen.out > bf.out");
		system("./D < gen.out > D.out");
		if (system("diff -w bf.out D.out")) {
			cout << "different\n";
			return 1;
		}
	}

	return 0;
}
