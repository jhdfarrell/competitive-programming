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

int gen(int l, int r) {
	return rand() % (r - l + 1) + l;
}

int main() {
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	// freopen(".in", "r", stdin); freopen(".out", "w", stdout);
	// freopen(".in", "r", stdin); freopen(".out", "w", stdout);

	srand(time(NULL));
	const int N = 1000, V = 1000000000;
	int n = gen(1, N);
	cout << n << '\n';
	vector<pair<int, int>> a(n + 1), b(n + 1);
	rep(i, 1, n) a[i].fi = rand(), b[i].fi = rand(), a[i].se = b[i].se = i;
	sort(a.begin() + 1, a.end()); sort(b.begin() + 1, b.end());
	for (int i = 1; i < n; ++i) {
		int u = a[i].se, v = a[i + 1].se, w = gen(1, V);
		cout << u << ' ' << v << ' ' << w << '\n';
	}
	for (int i = 1; i < n; ++i) {
		int u = b[i].se, v = b[i + 1].se, w = gen(1, V);
		cout << u << ' ' << v << ' ' << w << '\n';
	}

	return 0;
}
