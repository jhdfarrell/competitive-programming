#include <cstdio>
#include <algorithm>

using namespace std;

const int maxn = 100005, maxm = 200005;

struct Plane {
    int a = 0, b = 0;
    const bool operator<(const Plane oth) const {
        return a < oth.a;
    }
};

struct TreeArr {
#define lowbit(x) (x&-x)
    int ln, arr[maxm] = {};
    void add(int i, int x) {
        for (int s = i; s <= ln; s += lowbit(s))
            arr[s] += x;
    }
    void clear() {
        for (int s = 0; s <= ln; s++)
            arr[s] = 0;
    }
    int query(int i) {
        int rtn = 0;
        for (int s = i; s; s -= lowbit(s))
            rtn += arr[s];
        return rtn;
    }
};

int n, m1, m2, disc[maxm], pro[2][maxm];
Plane plane[2][maxm];
TreeArr tree;

int main() {
    // Input
    scanf("%d%d%d", &n, &m1, &m2);
    for (int i = 1; i <= m1; i++) {
        scanf("%d%d", &plane[0][i].a, &plane[0][i].b);
        disc[((i - 1) << 1) + 1] = plane[0][i].a;
        disc[((i - 1) << 1) + 2] = plane[0][i].b;
    }
    for (int i = 1; i <= m2; i++) {
        scanf("%d%d", &plane[1][i].a, &plane[1][i].b);
        disc[(m1 << 1) + ((i - 1) << 1) + 1] = plane[1][i].a;
        disc[(m1 << 1) + ((i - 1) << 1) + 2] = plane[1][i].b;
    }
    sort(plane[0] + 1, plane[0] + m1 + 1);
    sort(plane[1] + 1, plane[1] + m2 + 1);

    // Solve
    const int ln = (m1 << 1) + (m2 << 1);
    tree.ln = ln;
    sort(disc + 1, disc + ln + 1);
    // for (int i = 1; i <= ln; i++)
    //     printf("%d ", disc[i]);
    for (int i = 1; i <= m1; i++) {
        plane[0][i].a = lower_bound(disc + 1, disc + ln + 1, plane[0][i].a) - disc;
        plane[0][i].b = lower_bound(disc + 1, disc + ln + 1, plane[0][i].b) - disc;
        // printf("discretized: %d %d\n", plane[0][i].a, plane[0][i].b);
        
        // Differencing
        tree.add(plane[0][i].a, 1), tree.add(plane[0][i].b + 1, -1);

        // Solve
        pro[0][tree.query(plane[0][i].a)]++;
        printf("tree:%d\n", tree.query(plane[0][i].a));
    }
    
    tree.clear();
    
    for (int i = 1; i <= m2; i++) {
        plane[1][i].a = lower_bound(disc + 1, disc + ln + 1, plane[1][i].a) - disc;
        plane[1][i].b = lower_bound(disc + 1, disc + ln + 1, plane[1][i].b) - disc;
        // printf("discretized: %d %d\n", plane[1][i].a, plane[1][i].b);

        // Differencing
        tree.add(plane[1][i].a, 1), tree.add(plane[1][i].b + 1, -1);

        // Solve
        pro[1][tree.query(plane[1][i].a)]++;
    }

    // Sum pro[][]
    for (int r = 0; r < 2; r++) {
        for (int i = 2; i <= ln; i++) {
            pro[r][i] += pro[r][i - 1];
        }
    }

    // Enumerate bridge number of Zone 0
    int ans = 0;
    for (int br0 = 0; br0 <= n; br0++) {
        printf("br0:%d, br1:%d, stop0(%d)+stop1(%d)=%d\n", br0, n - br0, pro[0][br0], pro[1][n - br0], pro[0][br0] + pro[1][n - br0]);
        ans = max(ans, pro[0][br0] + pro[1][n - br0]);
    }

    // output the answer
    printf("%d", ans);

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}