#include <cstdio>
#define lowbit(x) (x&-x)

using namespace std;

const int max_code = 362880;

struct BinTree {
    int n = 9, arr[10] = {};
    void add(int i, int x) {
        for (; i <= 9; i += lowbit(i))
            arr[i] += x;
    }
    int query(int i) {
        int rtn = 0;
        for (; i; i -= lowbit(i))
            rtn += arr[i];
        return rtn;
    }
};

inline int encode(int val) {
    int rtn = 0, lim = max_code, pow = 1;
    BinTree tree;
    for (int i = 0, tmp; i < 9; i++) {
        lim /= 9 - i;
        tmp = val / pow % 10, pow *= 10;
        rtn += (tmp - tree.query(tmp + 1)) * lim;
        // printf("i:%d lim:%d tmp:%d, out:%d\n", i, lim, tmp, (tmp - tree.query(tmp + 1)) * lim);
        tree.add(tmp + 1, 1);
    }
    return rtn;
}
inline int decode(int code) {
    int rtn = 0, lim = max_code, pow = 1, a[10];
    for (int i = 0; i < 9; i++)
        a[i] = i;
    for (int i = 0, tmp; i < 9; i++) {
        lim /= 9 - i;
        tmp = code / lim % (9 - i);
        rtn += a[tmp] * pow, pow *= 10;
        for (int j = tmp; j + i + 1 < 9; j++)
            a[j] = a[j + 1];
        // printf("i:%d lim:%d tmp:%d, out:%d\n", i, lim, tmp, tmp * (pow / 10));
    }
    return rtn;
}

inline int pow(int base, int exp) {
    int rtn = 1;
    while (exp) {
        if (exp & 1)
            rtn *= base;
        base *= base;
        exp >>= 1;
    }
    return rtn;
}

inline int check(int num, int ind) {
    return num / pow(10, 9 - ind) % 10;
}
inline int findZero(int num) {
    for (int i = 1, pw = 1e8; i <= 9; i++, pw /= 10)
        if (!(num / pw % 10))
            return i;
}

inline int goUp(int num, int pos) {
    const int an = check(num, pos - 3);
    return num - an * pow(10, 9 - (pos - 3)) + an * pow(10, 9 - pos);
}
inline int goDown(int num, int pos) {
    const int an = check(num, pos + 3);
    return num - an * pow(10, 9 - (pos + 3)) + an * pow(10, 9 - pos);
}
inline int goLeft(int num, int pos) {
    const int an = check(num, pos - 1);
    return num - an * pow(10, 9 - (pos - 1)) + an * pow(10, 9 - pos);
}
inline int goRight(int num, int pos) {
    const int an = check(num, pos + 1);
    return num - an * pow(10, 9 - (pos + 1)) + an * pow(10, 9 - pos);
}

int n, dis_p[max_code], dis_n[max_code];

int st_p = 0, ed_p = 1, a_p[max_code], step_p[max_code] = { 0 };
int st_n = 0, ed_n = 1, a_n[max_code] = { 123804765 }, step_n[max_code] = { 0 };
int cur, cur_e, step, pos, ck[10];

void dbfs() {
    a_p[0] = n;
    while (true) {
        // printf("new: st_p:%d(%d,%d), ed_p:%d, st_n:%d(%d,%d), ed_n:%d\n", st_p, a_p[st_p], step_p[st_p], ed_p, st_n, a_n[st_n], step_n[st_n], ed_n);
        if (step_p[st_p] <= step_n[st_n]) {
            cur = a_p[st_p], cur_e = encode(cur);
            step = step_p[st_p];
            st_p++;
            
            if (dis_p[cur_e])
                continue;
            if (cur == 123804765 || dis_n[cur_e]) {
                printf("%d", step + dis_n[cur_e]);
                return;
            }
            dis_p[cur_e] = step;

            for (int i = 1; i <= 9; i++)
                ck[i] = check(cur, i);
            pos = findZero(cur);
            if (ck[1] && ck[2] && ck[3]) {
                a_p[ed_p] = goUp(cur, pos);
                step_p[ed_p] = step + 1;
                ed_p++;
            }
            if (ck[7] && ck[8] && ck[9]) {
                a_p[ed_p] = goDown(cur, pos);
                step_p[ed_p] = step + 1;
                ed_p++;
            }
            if (ck[1] && ck[4] && ck[7]) {
                a_p[ed_p] = goLeft(cur, pos);
                step_p[ed_p] = step + 1;
                ed_p++;
            }
            if (ck[3] && ck[6] && ck[9]) {
                a_p[ed_p] = goRight(cur, pos);
                step_p[ed_p] = step + 1;
                ed_p++;
            }
        } else {
            cur = a_n[st_n], cur_e = encode(cur);
            step = step_n[st_n];
            st_n++;

            if (dis_n[cur_e])
                continue;
            if (cur == n || dis_p[cur_e]) {
                printf("%d", step + dis_p[cur_e]);
                return;
            }
            dis_n[cur_e] = step;

            for (int i = 1; i <= 9; i++)
                ck[i] = check(cur, i);
            pos = findZero(cur);
            if (ck[1] && ck[2] && ck[3]) {
                a_n[ed_n] = goUp(cur, pos);
                step_n[ed_n] = step + 1;
                ed_n++;
            }
            if (ck[7] && ck[8] && ck[9]) {
                a_n[ed_n] = goDown(cur, pos);
                step_n[ed_n] = step + 1;
                ed_n++;
            }
            if (ck[1] && ck[4] && ck[7]) {
                a_n[ed_n] = goLeft(cur, pos);
                step_n[ed_n] = step + 1;
                ed_n++;
            }
            if (ck[3] && ck[6] && ck[9]) {
                a_n[ed_n] = goRight(cur, pos);
                step_n[ed_n] = step + 1;
                ed_n++;
            }
        }
    }
}

int main() {
    scanf("%d", &n);
    dbfs();

#ifndef ONLINE_JUDGE
    main();
#endif

    return 0;
}