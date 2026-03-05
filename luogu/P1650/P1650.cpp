#include <cstdio>
#include <cstdlib>
#include <algorithm>
using namespace std;

const int maxn = 2007;

int n, ans, a[maxn], b[maxn];

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; i++)
        scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    
    for (int i = 1, j = 1, ei = n, ej = n; i <= ei && j <= ej;) {
        if (a[ei] > b[ej])
            ei--, ej--, ans++;
        else if (a[ei] < b[ej])
            i++, ej--, ans--;
        else if (a[i] > b[j])
            i++, j++, ans++;
        else if (a[i] < b[ej])
            i++, ej--, ans--;
        else
            i++, ej--;
    }
    if (ans)
        printf("%d00", ans<<1);
    else
        printf("0");

#ifndef ONLINE_JUDGE
    system("PAUSE");
#endif

    return 0;
}