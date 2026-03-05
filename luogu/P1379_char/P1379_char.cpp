#include <cstdio>
#include <cstring>
#include <unordered_map>
#define lowbit(x) (x&-x)

using namespace std;

const int max_code = 362880;

struct BinTree {
    int n = 9, arr[11] = {};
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

// inline int encode(const char val[11]) {
//     int rtn = 0, lim = max_code;
//     BinTree tree;
//     for (int i = 1, tmp; i <= 9; i++) {
//         lim /= 9 - i + 1;
//         tmp = int(val[i] - '0');
//         rtn += (tmp - tree.query(tmp + 1)) * lim;
//         // printf("i:%d lim:%d tmp:%d, out:%d\n", i, lim, tmp, (tmp - tree.query(tmp + 1)) * lim);
//         tree.add(tmp + 1, 1);
//     }
//     return rtn;
// }

inline short find(const char val[11], const char wd) {
    for (short i = 1; i <= 9; i++)
        if (val[i] == wd)
            return i;
}

inline void goUp(char rtn[11], const char val[11], short pos) {
    strcpy(rtn, val);
    rtn[pos] = val[pos - 3];
    rtn[pos - 3] = val[pos];
}
inline void goDown(char rtn[11], const char val[11], short pos) {
    strcpy(rtn, val);
    rtn[pos] = val[pos + 3];
    rtn[pos + 3] = val[pos];
}
inline void goLeft(char rtn[11], const char val[11], short pos) {
    strcpy(rtn, val);
    rtn[pos] = val[pos - 1];
    rtn[pos - 1] = val[pos];
}
inline void goRight(char rtn[11], const char val[11], short pos) {
    strcpy(rtn, val);
    rtn[pos] = val[pos + 1];
    rtn[pos + 1] = val[pos];
}

char n[11];
unordered_map<string, short> dis_p, dis_n;

int st_p = 1, ed_p = 2;
short step_p[max_code] = { 0 };
char a_p[max_code][11];

int st_n = 1, ed_n = 2;
short step_n[max_code] = { 0 };
char a_n[max_code][11];

short pos, step;
char cur[11];

void dbfs() {
    strcpy(a_p[1], n);
    strcpy(a_n[1], "0123804765");

    while (true) {
        // strcpy(cur, a_p[st_p]);
        // printf("%s(%d,%d) ", cur, step_p[st_p], dis_n[cur]);
        // strcpy(cur, a_n[st_n]);
        // printf("%s(%d,%d) %d~%d %d~%d\n", cur, step_n[st_n], dis_p[cur], st_p, ed_p, st_n, ed_n);
        if (step_p[st_p] <= step_n[st_n]) {
            strcpy(cur, a_p[st_p]), step = step_p[st_p];
            st_p++;

            if (dis_p[cur])
                continue;
            if (!strcmp(cur, "0123804765") || dis_n[cur]) {
                printf("%hd", step + dis_n[cur]);
                return;
            }
            dis_p[cur] = step;

            short pos = find(cur, '0');
            // printf("%hd\n", pos);
            step++;
            if (cur[1] - '0' && cur[2] - '0' && cur[3] - '0') {
                goUp(a_p[ed_p], cur, pos);
                step_p[ed_p] = step;
                ed_p++;
            }
            if (cur[7] - '0' && cur[8] - '0' && cur[9] - '0') {
                goDown(a_p[ed_p], cur, pos);
                step_p[ed_p] = step;
                ed_p++;
            }
            if (cur[1] - '0' && cur[4] - '0' && cur[7] - '0') {
                goLeft(a_p[ed_p], cur, pos);
                step_p[ed_p] = step;
                ed_p++;
            }
            if (cur[3] - '0' && cur[6] - '0' && cur[9] - '0') {
                goRight(a_p[ed_p], cur, pos);
                step_p[ed_p] = step;
                ed_p++;
            }
        } else {
            strcpy(cur, a_n[st_n]), step = step_n[st_n];
            st_n++;

            if (dis_n[cur])
                continue;
            if (!strcmp(cur, n) || dis_p[cur]) {
                printf("%hd", step + dis_p[cur]);
                return;
            }
            dis_n[cur] = step;

            short pos = find(cur, '0');
            // printf("%hd\n", pos);
            step++;
            if (cur[1] - '0' && cur[2] - '0' && cur[3] - '0') {
                goUp(a_n[ed_n], cur, pos);
                step_n[ed_n] = step;
                ed_n++;
            }
            if (cur[7] - '0' && cur[8] - '0' && cur[9] - '0') {
                goDown(a_n[ed_n], cur, pos);
                step_n[ed_n] = step;
                ed_n++;
            }
            if (cur[1] - '0' && cur[4] - '0' && cur[7] - '0') {
                goLeft(a_n[ed_n], cur, pos);
                step_n[ed_n] = step;
                ed_n++;
            }
            if (cur[3] - '0' && cur[6] - '0' && cur[9] - '0') {
                goRight(a_n[ed_n], cur, pos);
                step_n[ed_n] = step;
                ed_n++;
            }
        }
    }
}

int main() {
    n[0] = '0';
    for (int i = 1; i <= 9; i++)
        n[i] = getchar();
    n[10] = '\0';
    dbfs();

#ifndef ONLINE_JUDGE
    main();
#endif

    return 0;
}