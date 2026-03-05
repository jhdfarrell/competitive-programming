#include <iostream>
#include <string>

// #ifndef ONLINE_JUDGE
// #define ONLINE_JUDGE
// #endif

#ifdef ONLINE_JUDGE
#define TEST
#endif
#ifndef TEST
#define DEBUG
#endif

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    string str;
    cin >> str;
    cout << '/';
    for (int i = 1; str[i] != ']'; ++i) {
        if (str[i] <= 'Z')
            cout << char(str[i] + 'a' - 'A');
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}