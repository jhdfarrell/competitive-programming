#include <cstdio>
#include <algorithm>
#include <queue>

using namespace std;

const int maxn = 512345;

struct Sec {
    int l, r;

    bool operator<(const Sec oth) const {
        return r - l < oth.r - oth.l;
    }
};

int T, n, m, k;
priority_queue<Sec, vector<Sec>> que;

int main() {
    scanf("%d", &T);
    while (T--) {
        scanf("%d%d%d", &n, &m, &k);
        int l = 1;
        for (int i = 1, a, lst; i <= n; i++) {
            scanf("%d", &a);
            if (i > 1 && a != lst) {
                que.push((Sec) { l, i - 1 });
                l = i;
            }
            lst = a;
        }
        que.push((Sec) { l, n });

        // auto p = que;
        // while (!p.empty()) {
        //     printf("%d %d\n", p.top().l, p.top().r);
        //     p.pop();
        // }

        while (m--) {
            int r = que.top().r, l = que.top().l;
            int mid = (l + r) >> 1;
            if (l == r)
                break;
            que.pop();
            // printf("%d %d %d\n", l, r, mid);
            if (r - l + 1 > 2) {
                if ((r - l) >> 1 & 1) {
                    que.push((Sec) { l, mid - 1 });
                    que.push((Sec) { mid + 1, r });
                    que.push((Sec) { mid, mid });
                } else {
                    que.push((Sec) { l, mid - 2 });
                    que.push((Sec) { mid, r });
                    que.push((Sec) { mid - 1, mid - 1 });
                }
            } else {
                que.push((Sec) { l, l });
                que.push((Sec) { r, r });
            }
        }

        printf("%d\n", que.size());

        while (!que.empty())
            que.pop();
    }

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}