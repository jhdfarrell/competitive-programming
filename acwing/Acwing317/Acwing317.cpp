#include <iostream>
#include <cstdio>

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

constexpr int maxl = 11, maxd = 31, mod = 11380;

int op[maxl][maxl][maxl][maxd], of[maxl][maxl][maxl][maxd];
int p[maxl][maxl][maxl][maxd], f[maxl][maxl][maxl][maxd];

int main() {
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int L1, L2, L3, D;
    cin >> L1 >> L2 >> L3 >> D;
    for (int l1 = 0; l1 <= L1; ++l1) {
        for (int l2 = 0; l2 <= L2; ++l2) {
            for (int l3 = 0; l3 <= L3; ++l3) {
                int OP = 0, OF = 0;
                for (int d = 0; d <= D; ++d) {
                    int &P = p[l1][l2][l3][d], &F = f[l1][l2][l3][d];
                    
                    if (l1 == 0 && l2 == 0 && l3 == 0) {
                        if (!d) P = F = 1;
                        else if (d) P = F = 0;
                        break;
                    }
                    
                    if (l1) F = p[l1 - 1][l2][l3][d - 1];
                    else if (l2) F = p[l1][l2 - 1][l3][d - 1];
                    else F = p[l1][l2][l3 - 1][d - 1];
                    
                    OF = (OF + F) % mod;
                    of[l1][l2][l3][d] = OF;

                    P = F;
                    for (int t1 = 0; t1 <= l1; ++t1) {
                        for (int t2 = 0; t2 <= l2; ++t2) {
                            for (int t3 = 0; t3 <= l3; ++t3) {
                                if (t1 == 0 && t2 == 0 && t3 == 0 || t1 == l1 && t2 == l2 && t3 == l3)
                                    continue;
                                const int FT = f[t1][t2][t3][d], PT = p[l1 - t1][l2 - t2][l3 - t3][d];
                                const int OFT = of[t1][t2][t3][d], OPT = op[l1 - t1][l2 - t2][l3 - t3][d];
                                P = (P + FT * OPT + OFT * PT - FT * PT) % mod;
                            }
                        }
                    }
                    
                    OP = (OP + P) % mod;
                    op[l1][l2][l3][d] = OP;
                }
            }
        }
    }
    cout << p[L1][L2][L3][D];

    #ifndef TEST
    while (true);
    #endif

    return 0;
}