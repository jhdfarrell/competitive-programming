#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#ifndef ONLINE_JUDGE
// #define DEBUG
#endif

using namespace std;

typedef unordered_map<string, int> um;

int cnt = 0;
string A, B, rules[8][2];

inline void getInput() {
    cin >> A >> B;
    while (cin >> rules[++cnt][0] >> rules[cnt][1]) {
    #ifndef ONLINE_JUDGE
        if (rules[cnt][0] == "0")
            break;
    #endif
    }
    --cnt;
}

struct QueNode {
    string str;
    int step;
};

inline void subAll(queue<QueNode> &que, um &vis_this, um &vis_ano, QueNode &fr, int ord) {
    for (int i = 1; i <= cnt; ++i) {
        for (int j = 0; j < fr.str.length(); ++j) {
            j = fr.str.find(rules[i][ord], j);
            if (j != fr.str.npos) {
                string app = fr.str.substr(0, j)
                    + rules[i][!ord]
                    + fr.str.substr(j + rules[i][ord].length());
                if (!vis_this[app]) {
                #ifdef DEBUG
                    cout << "try: " << app << '\n';
                #endif
                    vis_this[app] = fr.step + 2;
                    if (vis_ano[app]) {
                        cout << fr.step + vis_ano[app];
                    #ifndef ONLINE_JUDGE
                        while (1);
                    #endif
                        exit(0);
                    }
                    que.push({app, fr.step + 1});
                }
            } else break;
        }
    }
}

inline void debfs() {
    um visA, visB;
    queue<QueNode> que_posit, que_negit;

    que_posit.push({A, 0});
    que_negit.push({B, 0});
    visA[A] = visB[B] = 1;
    while (!que_posit.empty() && !que_negit.empty()) {
        QueNode fr_posit = que_posit.front();
        QueNode fr_negit = que_negit.front();
        que_posit.pop(); que_negit.pop();
    #ifdef DEBUG
        cout << fr_posit.str << ' ' << fr_posit.step << '\n';
        cout << fr_negit.str << ' ' << fr_negit.step << "\n\n";
    #endif

        subAll(que_posit, visA, visB, fr_posit, 0);
        subAll(que_negit, visB, visA, fr_negit, 1);
    }
}

int main() {
#ifdef ONLINE_JUDGE
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
#endif

    getInput();
    if (A == B) {
        cout << '0' << '\n';
        return 0;
    } else debfs();

    cout << "NO ANSWER!";
    
#ifndef ONLINE_JUDGE
    while (1);
#endif
    return 0;
}