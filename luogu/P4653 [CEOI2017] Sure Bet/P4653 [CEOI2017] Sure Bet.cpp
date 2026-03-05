#include <bits/stdc++.h>
#define REG register
using namespace std;

typedef long long LL;

const int maxn = 100007;
const int maxa = 10000007;

int n, a[maxn], b[maxn];
LL sum_a, sum_b, sum_all;

inline int intPow(int base, int degree) {
	int rtn = 1;
	for (int i = 1; i <= degree; i++)
		rtn *= base;
	return rtn;
}

inline LL inputDecToLL() {
	LL rtn = 0;
	char c;
	do c = getchar();
	while (c < '0' || c>'9');
	while (c >= '0' && c <= '9')
		rtn = rtn * 10 + c - '0', c = getchar();
	if (c != '.')
		return rtn * 10000;
	c = getchar();
	int dp = 0;
	while (c >= '0' && c <= '9')
		rtn = rtn * 10 + c - '0', dp++, c = getchar();
	while (dp < 4)
		rtn = rtn * 10, dp++;
	return rtn;
}

inline void printLLToDec(LL num) {
	printf("%lld.", num / 10000);
	for (int i = 1; i <= 4; i++)
		printf("%lld", num % intPow(10, 4 - i + 1) / intPow(10, 4 - i));
}

int main() {
	scanf("%d", &n);
	for (REG int i = 1; i <= n; i++) {
		a[i] = inputDecToLL();
		b[i] = inputDecToLL();
	}
	sort(a + 1, a + n + 1, greater<int>());
	sort(b + 1, b + n + 1, greater<int>());

	LL ta = 0, tb = 0, ans = 0;
	int ca = 0, cb = 0;
	while (ca <= n && cb <= n) {
		// printf("%lld %lld %d %d %lld\n", ta, tb, ca, cb, ta - ca * 10000 - cb * 10000);
		if (ta < tb) {
			if (ca < n)
				ta += a[++ca];
			else
				break;
		}
		else if (ta > tb) {
			if (cb < n)
				tb += b[++cb];
			else
				break;
		}
		else {
			if (a[ca + 1] >= b[cb + 1])
				ta += a[++ca];
			else
				tb += b[++cb];
		}
		ans = max(ans, min(ta - ca * 10000 - cb * 10000, tb - ca * 10000 - cb * 10000));
	}

	printLLToDec(ans);
#ifndef ONLINE_JUDGE
	system("PAUSE");
#endif
	return 0;
}