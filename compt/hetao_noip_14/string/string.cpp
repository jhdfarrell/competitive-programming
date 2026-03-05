#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <string>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <unordered_map>
#include <vector>
#include <cassert>
#include <cstdlib>
#include <iomanip>
#define fi first
#define se second
// #define int ll
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
using namespace std;
typedef long long ll;
typedef long double ldouble;

constexpr int inf_int = 0x3f3f3f3f;
constexpr ll inf_ll = 0x3f3f3f3f3f3f3f3fLL;

constexpr int maxn = 1000010, maxq = 1000010;

int n;
int s[maxn], t[maxn], f[maxn];

int main() {
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	freopen("string.in", "r", stdin); freopen("string.out", "w", stdout);
	// freopen("ex_string1.in", "r", stdin); freopen("ex_string1.my", "w", stdout);
	// freopen("ex_string2.in", "r", stdin); freopen("ex_string2.my", "w", stdout);
	// freopen("ex_string3.in", "r", stdin); freopen("ex_string3.my", "w", stdout);
	// freopen("ex_string4.in", "r", stdin); freopen("ex_string4.my", "w", stdout);
	// freopen("ex_string5.in", "r", stdin); freopen("ex_string5.my", "w", stdout);
	// freopen("ex_string6.in", "r", stdin); freopen("ex_string6.my", "w", stdout);

	int q;
	cin >> n >> q;
	string str_s, str_t;
	cin >> str_s; cin >> str_t;
	rep(i, 1, n) s[i] = (str_s[i - 1] - 'a');
	rep(i, 1, n) t[i] = (str_t[i - 1] - 'a');

	rep(i, 1, n) f[i + 1] = (t[i] - s[i] - f[i]) % 26;

	cout << ((f[n + 1]) % 26 == 0 ? "da" : "ne") << '\n';
	rep(idq, 1, q) {
		string str_b;
		int a, b;
		cin >> a >> str_b;
		b = str_b[0] - 'a';

		const int delta_f_same = (s[a] - b) % 26;
		if ((a + 1 & 1) == (n + 1 & 1))
			f[n + 1] = (f[n + 1] + delta_f_same) % 26;
		else
			f[n + 1] = (f[n + 1] - delta_f_same) % 26;

		s[a] = b;

		// f[a + 1] = (t[a] - s[a] - f[a]) % 26;
		// rep(j, a + 1, n) f[j + 1] = (t[j] - s[j] - f[j]) % 26;

		cout << ((f[n + 1]) % 26 == 0 ? "da" : "ne") << '\n';
	}

	return 0;
}
