#include <iostream>
#include <cstring>
#include <algorithm>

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

typedef long long ll;

using namespace std;

#ifdef DEBUG
constexpr bool debug = true;
#else
constexpr bool debug = false;
#endif

constexpr int maxn = 100005;
constexpr int maxm = 10005;

struct ListNode {
    int ind, folder;
    ListNode *lst, *nxt;
}emails[maxn];

inline void delList(const ListNode *elem) {
    elem->lst->nxt = elem->nxt;
    elem->nxt->lst = elem->lst;
}

int n, m, k;
int lft_folders[maxn];

inline void input() {
    memset(lft_folders, 0, sizeof(lft_folders));
    cin >> m >> n >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> emails[i].folder;
        emails[i].ind = i;
        emails[i].lst = &emails[i - 1];
        emails[i].nxt = &emails[i + 1];
        ++lft_folders[emails[i].folder];
    }
    emails[0].ind = 0, emails[n + 1].ind = n + 1;
    emails[0].nxt = &emails[1];
    emails[n + 1].lst = &emails[n];
}

inline void simulate() {
    int folder = 1, ln_window = 0, lft = n;
    ListNode *email_st = &emails[1], *email_ed;
    bool flag1 = false;
    while (lft) {
        while (!lft_folders[folder])
            ++folder;

        email_ed = email_st->lst, ln_window = 0;
        while (ln_window < k && lft_folders[folder]) {
            email_ed = email_ed->nxt;
            if (email_ed->ind == n + 1) {
                email_ed = email_ed->lst;
                break;
            }
            if (folder <= email_ed->folder && email_ed->folder < folder + k) {
                if (email_st == email_ed)
                    if (email_st->nxt->ind != n + 1)
                        email_st = email_st->nxt;
                    else email_st = email_st->lst;
                delList(email_ed), --lft, --lft_folders[email_ed->folder];
            } else ++ln_window;
        }

        while (ln_window < k && email_ed->nxt->ind == n + 1 && lft) {
            email_st = email_st->lst;
            if (email_st->ind == 0) {
                email_st = email_st->nxt;
                break;
            }
            if (folder <= email_st->folder && email_st->folder < folder + k) {
                if (email_st == email_ed)
                    if (email_ed->nxt->ind != n + 1)
                        email_ed = email_ed->nxt;
                    else email_ed = email_ed->lst;
                delList(email_st), --lft, --lft_folders[email_st->folder];
            } else ++ln_window;
        }

        while (lft_folders[folder]) {
            if (email_ed->nxt->ind == n + 1)
                break;
            email_st = email_st->nxt, email_ed = email_ed->nxt;
            if (folder <= email_ed->folder && email_ed->folder < folder + k) {
                if (email_st == email_ed)
                    if (email_st->nxt->ind != n + 1)
                        email_st = email_st->nxt;
                    else email_st = email_st->lst;
                delList(email_ed), --lft, --lft_folders[email_ed->folder];
            } else ++ln_window;
        }

        if (debug) cout << email_st->ind << ',' << email_ed->ind << '\n';

        if (lft_folders[folder] && !flag1)
            flag1 = true;
        else if (lft_folders[folder] && flag1) {
            cout << "NO\n";
            return;
        } else flag1 = false;
    }
    cout << "YES\n";
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = ".in";
    constexpr char *WRITE_FILE_NAME = ".out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif

    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    int T;
    cin >> T;
    while (T--) {
        input();
        simulate();
    }

    #ifndef TEST
    while (true);
    #endif

    return 0;
}