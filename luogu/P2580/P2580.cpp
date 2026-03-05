#include <iostream>
#include <algorithm>

using namespace std;

const int maxn = 10007;

int n, m;
string str;

bool vis[maxn << 1];
string hs[maxn << 1];


inline int myHash(string in) {
    int out = 0;
    for (int i = 0; i < in.length(); i++)
        out = (out * 27 + in[i] - int('a') + 1) % maxn;
    while (!hs[out].empty() && hs[out] != in)
        out++;
    return out;
}

int main() {
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> str;
        hs[myHash(str)] = str;
    }

    cin >> m;
    for (int i = 1, tmp; i <= m; i++) {
        cin >> str;
        tmp = myHash(str);
        if (hs[tmp] == str) {
            if (vis[tmp])
                cout << "REPEAT" << endl;
            else
                cout << "OK" << endl;
            vis[tmp] = 1;
        } else {
            cout << "WRONG" << endl;
        }
    }

#ifndef ONLINE_JUDGE
    system("pause");
#endif

    return 0;
}