#include <iostream>
#include <cstring>
#include <string>

#ifdef ONLINE_JUDGE
#define TEST
#else
#define TEST
#endif

#ifdef TEST
// #define FIO
#endif

#ifndef TEST
#define DEBUG
#endif

using namespace std;

constexpr int maxn = 100010;

int step[3], cup[4][maxn << 2], colors[4], top[4];
int tmp1[4][maxn << 2], tmp2[4], tmp3[4];

#ifdef DEBUG
inline void printarr(int arr[], int n) {
    for (int i = 1; i <= n; ++i)
        cout << arr[i] << ' ';
    cout << '\n';
}
#endif
int db;
inline void pour(int i, int j, int fst, int print_out) {
    if (colors[j] == 0)++db;
    if (print_out) {
        cout << i << ' ' << j << '\n';
        // printarr(cup[1], top[1]);
        // printarr(cup[2], top[2]);
        // printarr(cup[3], top[3]);
    }
    else ++step[fst];
    const int topcolor = cup[i][top[i]];
    if (topcolor != cup[j][top[j]])
        ++colors[j];
    while (cup[i][top[i]] == topcolor)
        cup[j][++top[j]] = cup[i][top[i]--];
    --colors[i];
}

inline void emptyfst(int fst, bool print_out) {
    db = 0;
    const int oth = 3 - fst;
    
    // empty cup fst first
    memcpy(cup, tmp1, sizeof(tmp1));
    memcpy(colors, tmp2, sizeof(tmp2));
    memcpy(top, tmp3, sizeof(tmp3));
    
    const bool flag = (cup[1][1] == cup[2][1]);
    
    step[fst] = 0;
    while (colors[fst] > 1 && cup[fst][top[fst]] == cup[oth][top[oth]])
        pour(fst, oth, fst, print_out);
    if (colors[fst] > 1 && cup[fst][top[fst]] == cup[fst][1])
        pour(oth, 3, fst, print_out);
    while (colors[fst] > 1) {
        if (cup[fst][top[fst]] == cup[oth][top[oth]])
            pour(fst, oth, fst, print_out);
        else pour(fst, 3, fst, print_out);
    }
    // if (colors[3] && cup[fst][top[fst]] == cup[3][top[3]])
    //     if (cup[fst][1] == cup[oth][1])
    //         pour(fst, 3, fst, print_out);
    //     else pour(3, fst, fst, print_out);

    while (colors[oth] > 1 || (cup[oth][top[oth]] == cup[fst][top[fst]] && top[3])) {
        if (cup[oth][top[oth]] == cup[fst][top[fst]] || top[fst] == 0)
            pour(oth, fst, fst, print_out);
        else pour(oth, 3, fst, print_out);
    }
    if (colors[3])
        pour(3, oth, fst, print_out);
    // if (!(db <= 2 && flag || db <= 1))
    //     while (true);
}

int main() {
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";

    #ifdef FIO
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef DEBUG
    constexpr bool debug = true;
    #else
    constexpr bool debug = false;
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T;
    
    cin >> T;
    while (T--) {
        memset(cup, 0, sizeof(cup));
        memset(colors, 0, sizeof(colors));
        memset(top, 0, sizeof(top));

        int n, p;
        string stra, strb;

        cin >> n >> p >> stra >> strb;
        for (int i = 0; i < n; ++i) {
            cup[1][++top[1]] = stra[i] - '0';
            if (cup[1][top[1]] != cup[1][top[1] - 1])
                ++colors[1];
            else --top[1];
        }
        for (int i = 0; i < n; ++i) {
            cup[2][++top[2]] = strb[i] - '0';
            if (cup[2][top[2]] != cup[2][top[2] - 1])
                ++colors[2];
            else --top[2];
        }

        int predict_ans;
        if (p == 1) {
            if (colors[1] == 1 && colors[2] == 1)
                cout << "0\n";
            else if (colors[1] + colors[2] == 3)
                cout << "1\n";
            else if (cup[1][1] == cup[2][1])
                cout << colors[1] + colors[2] << '\n';
            else cout << colors[1] + colors[2] - 1 << '\n';
            continue;
        } else {
            if (colors[1] == 1 && colors[2] == 1)
                predict_ans = 0;
            else if (colors[1] + colors[2] == 3)
                predict_ans = 1;
            else if (cup[1][1] == cup[2][1])
                predict_ans = colors[1] + colors[2];
            else predict_ans = colors[1] + colors[2] - 1;
        }

        memcpy(tmp1, cup, sizeof(tmp1));
        memcpy(tmp2, colors, sizeof(tmp2));
        memcpy(tmp3, top, sizeof(tmp3));

        step[1] = step[2] = 0;
        emptyfst(1, false);
        emptyfst(2, false);
        
        if (step[1] <= step[2]) {
            cout << step[1] << '\n';
            if (p != 1) emptyfst(1, true);
        } else {
            cout << step[2] << '\n';
            if (p != 1) emptyfst(2, true);
        }
    }
    
    #ifndef TEST
    while (true);
    #endif

    return 0;
}