#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <iostream>
#ifndef ONLINE_JUDGE
// #define DEBUG
// #define DEBUG_COND true
// #define DEBUG1
#endif

using namespace std;

// declare
void dfs(int layer);

int n;
int mp[6][7][5];
inline void getInput(int mp[7][5]) {
    scanf("%d", &n);
    for (int j = 0; j < 5; ++j) {
        int inp;
        for (int i = 0; ; ++i) {
            scanf("%d", &inp);
            if (!inp)
                break;
            mp[i][j] = inp;
        }
    }
}

bool removed[7][5];
inline bool prepareRowRemove(const int mp[7][5], const bool clear_removed = true) {
    if (clear_removed)
        memset(removed, 0, sizeof(removed));
    
    bool rtn = false;
    for (int i = 0; i < 7; ++i) {
        bool found = false;
        int cons_color, cons_num = 0;
        for (int j = 0; j < 5; ++j) {
            if (mp[i][j]) {
                found = true;
                if (cons_color == mp[i][j] || !cons_num) {
                    cons_color = mp[i][j];
                    if (++cons_num >= 3) {
                        removed[i][j - 2] = removed[i][j - 1] = removed[i][j] = 1;
                        rtn = true;
                    }
                } else {
                    cons_color = mp[i][j];
                    cons_num = 1;
                }
            } else cons_num = 0;
        }
        if (!found)
            break;
    }
#ifdef DEBUG1
    puts("\nprepareRowRemove function end");
#endif
    return rtn;
}
inline bool prepareColRemove(const int mp[7][5], const bool clear_removed = false) {
    if (clear_removed)
        memset(removed, 0, sizeof(removed));

    bool rtn = false;
    for (int j = 0; j < 5; ++j) {
        int cons_color, cons_num = 0;
        for (int i = 0; i < 7; ++i) {
            if (mp[i][j]) {
                if (cons_color == mp[i][j] || !cons_num) {
                    cons_color = mp[i][j];
                    if (++cons_num >= 3) {
                        removed[i - 2][j] = removed[i - 1][j] = removed[i][j] = 1;
                        rtn = true;
                    }
                } else {
                    cons_color = mp[i][j];
                    cons_num = 1;
                }
            } else {
                cons_num = 0;
                break;
            }
        }
    }
#ifdef DEBUG1
    puts("prepareColRemove function end");
#endif
    return rtn;
}
inline void removeRecorded(int mp[7][5]) {
    for (int i = 0; i < 7; ++i) {
        bool found = false;
        for (int j = 0; j < 5; ++j) {
            if (mp[i][j]) {
                found = true;
                if (removed[i][j]) {
                    removed[i][j] = false;
                    mp[i][j] = 0;
                }
            }
        }
        if (!found)
            break;
    }
#ifdef DEBUG1
    puts("removeRecorded function end");
#endif
}
inline void fall(int mp[7][5]) {
    for (int j = 0; j < 5; ++j) {
        int block_ind = 0, empty_ind = 0;
        while (true) {
            while (!mp[block_ind][j] && block_ind < 7)
                ++block_ind;
            if (block_ind == 7)
                break;
            
            while (mp[empty_ind][j] && empty_ind < block_ind)
                ++empty_ind;
            if (empty_ind < block_ind)
                swap(mp[empty_ind][j], mp[block_ind][j]);

            ++block_ind;
        }
    }
#ifdef DEBUG1
    puts("fall function end");
#endif
}
inline bool isEmpty(int mp[7][5]) {
    for (int j = 0; j < 5; ++j) {
        if (mp[0][j])
            return false;
    }
    return true;
}

int steps[5][3];
inline void trySwap(const int mp[7][5], const int layer, const int i, const int j) {
    memcpy(::mp[layer + 1], mp, sizeof(::mp[layer + 1]));
    swap(::mp[layer + 1][i][j], ::mp[layer + 1][i][j + 1]);
    if (mp[i][j]) {
        steps[layer][0] = j;
        steps[layer][1] = i;
        steps[layer][2] = 1;
        if (!mp[i][j + 1])
            fall(::mp[layer + 1]);
    } else {
        steps[layer][0] = j + 1;
        steps[layer][1] = i;
        steps[layer][2] = -1;
        fall(::mp[layer + 1]);
    }
    dfs(layer + 1);
}
inline void move(const int mp[7][5], const int layer) {
    for (int j = 0; j < 5; ++j) {
        for (int i = 0; i < 7; ++i) {
            if (mp[i][j]) {
                if (j < 4)
                    trySwap(mp, layer, i, j);
                if (j && !mp[i][j - 1])
                    trySwap(mp, layer, i, j - 1);
            }
        }
    }
}

#ifdef DEBUG
inline void printMp(const int mp[7][5]) {
    for (int i = 7 - 1; ~i; --i) {
        for (int j = 0; j < 5; ++j)
            printf("%d ", mp[i][j]);
        puts("");
    }
}
inline void printSteps() {
    for (int i = 0; i < n; ++i)
        printf("(%d,%d,%d) ", steps[i][0], steps[i][1], steps[i][2]);
    puts("");
}
#endif

void dfs(int layer) {
#ifdef DEBUG
    if (DEBUG_COND) {
        puts("");
        printf("in layer: %d, progress: begin\n", layer);
        puts("map:");
        printMp(mp[layer]);
        puts("steps:");
        printSteps();
    }
#endif
    
    while (prepareRowRemove(mp[layer]) | prepareColRemove(mp[layer])) {
        removeRecorded(mp[layer]);
        fall(mp[layer]);
    #ifdef DEBUG
        if (DEBUG_COND) {
            printf("in layer: %d, progress: removing\n", layer);
            puts("map:");
            printMp(mp[layer]);
        }
    #endif
    }
#ifdef DEBUG
    if (DEBUG_COND) {
        puts("");
        printf("in layer: %d, progress: removed\n", layer);
        puts("map:");
        printMp(mp[layer]);
    }
#endif
    
    if (layer == n) {
        if (isEmpty(mp[layer])) {
            for (int i = 0; i < n; ++i)
                printf("%d %d %d\n", steps[i][0], steps[i][1], steps[i][2]);
        #ifndef ONLINE_JUDGE
            while (1);
        #endif
            exit(0);
        } else return;
    }
    
    move(mp[layer], layer);
#ifdef DEBUG
    if (DEBUG_COND) {
        puts("");
        printf("in layer: %d, progress: end\n", layer);
        steps[layer][0] = steps[layer][1] = steps[layer][2] = 0;
    }
#endif
}

int main() {
    getInput(mp[0]);
    dfs(0);
    puts("-1");

#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}