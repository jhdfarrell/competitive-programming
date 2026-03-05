#include <cstdio>
#include <cmath>
#include <algorithm>
using namespace std;

const int maxn = 10007;

int n;
double ans = 1000000002, x[maxn], y[maxn];

inline double dis(double x1, double y1, double x2, double y2) {
    return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%lf%lf", &x[i], &y[i]);
        for (int j = 1; j < i; j++)
            ans = min(ans, dis(x[i], y[i], x[j], y[j]));
    }

    printf("%.4lf", ans);
    
#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif

    return 0;
}