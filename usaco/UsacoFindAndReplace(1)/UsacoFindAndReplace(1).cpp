#include <iostream>

#ifdef ONLINE_JUDGE
#define TEST
#else
// #define TEST
#endif

#ifdef TEST
// #define FIO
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
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "";
    constexpr char *WRITE_FILE_NAME = "";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here


    #ifndef TEST
    while (true);
    #endif

    return 0;
}