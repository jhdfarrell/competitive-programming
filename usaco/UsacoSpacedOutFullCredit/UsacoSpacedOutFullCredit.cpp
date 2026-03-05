#include <cstdio>
using namespace std;
int by_row[1000][2], by_col[1000][2];
constexpr int max(const int a, const int b) { return a > b ? a : b; };
inline int read() {
    char c;
    int rtn = 0;
    do c = getchar();
    while (c < '0' || c>'9');
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - 48, c = getchar();
    return rtn;
}
int main() {
    int n, x, ans1 = 0, ans2 = 0;
    n = read();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            x = read(), by_row[i][j & 1] += x, by_col[j][i & 1] += x;
    for (int i = 0; i < n; ++i)
        ans1 += max(by_row[i][0], by_row[i][1]), ans2 += max(by_col[i][0], by_col[i][1]);
    printf("%d", max(ans1, ans2));
    return 0;
}