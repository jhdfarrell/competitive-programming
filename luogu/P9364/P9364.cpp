#include <iostream>
#include <algorithm>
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

constexpr int max(const int a, const int b) { return a > b ? a : b; }
int readInt() {
    char c;
    int rtn = 0;
    do c = getchar();
    while (c < '0' || c > '9');
    while (c >= '0' && c <= '9')
        rtn = (rtn << 3) + (rtn << 1) + c - '0', c = getchar();
    return rtn;
}
void readStr(string &str, string &pre, string &suf) {
    char c;
    pre.clear(), suf.clear();
    do c = getchar();
    while (c < 'a' || c > 'z');
    str += c, pre += c, c = getchar();
    while (c >= 'a' && c <= 'z')
        str += c, pre += c, suf += c, c = getchar();
    pre.erase(--pre.end());
}

struct Trie {
    bool val;
    Trie *nxt[26];
    Trie() {
        val = false;
        for (int i = 0; i < 26; ++i)
            nxt[i] = nullptr;
    }
    void add(const string &str, const int i = 0) {
        if (i == str.length())
            val = true;
        else {
            Trie **tnxt = &nxt[str[i] - 'a'];
            if (*tnxt == nullptr)
                *tnxt = new Trie;
            (*tnxt)->add(str, i + 1);
        }
    }
    bool query(const string &str, const int i = 0) const {
        if (i == str.length())
            return val;
        Trie *const *tnxt = &nxt[str[i] - 'a'];
        if (*tnxt == nullptr)
            return false;
        return (*tnxt)->query(str, i + 1);
    }
};

struct Str { string str, pre, suf; } strs[100010];

bool cmpLn(const Str &a, const Str &b) { return a.str.size() < b.str.size(); }

int main() {
    // type in your program here
    int n, ans = 0;
    Trie trie;
    
    n = readInt();
    for (int i = 1; i <= n; ++i)
        readStr(strs[i].str, strs[i].pre, strs[i].suf);
    sort(strs + 1, strs + n + 1, cmpLn);

    trie.val = true;
    for (int i = 1; i <= n; ++i) {
        const string &str = strs[i].str, &pre = strs[i].pre, &suf = strs[i].suf;
        if (!pre.size() || trie.query(pre) && trie.query(suf))
            trie.add(str), ans = max(str.length(), ans);
    }
    
    cout << ans;

    #ifndef TEST
    while (true);
    #endif

    return 0;
}