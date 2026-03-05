#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cstring>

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

int k;

class UnionSet {
private:
    // map<vector<int>, vector<int>> fa;
    // map<vector<int>, int> sz;
    vector<int> fa[110][20];
    int sz[110][20];
public:
    inline void reset();
    vector<int> find(const vector<int> x);
    inline void merge(const vector<int> a, const vector<int> b);
    inline int getSize(const vector<int> x);
}st;

class Map {
public:
    constexpr static int max_side_len = 110, width = 10;
    constexpr static int mvs[4][2] = { {0,1},{0,-1},{1,0},{-1,0} };
    char mp[max_side_len][width + 10];
    int side_len;
public:
    inline void reset() {
        
    }
    inline void print() {
        for (int i = 1; i <= side_len; ++i) {
            for (int j = 1; j <= width; ++j)
                cout << mp[i][j];
            cout << '\n';
        }
    }
    inline void input() {
        cin >> side_len >> k;
        for (int i = 1; i <= side_len; ++i) {
            string line;
            cin >> line;
            for (int j = 1; j <= width; ++j)
                mp[i][j] = line[j - 1];
        }
    }
    inline bool posValid(vector<int> pos) {
        return pos[0] > 0 && pos[1] > 0 && pos[0] <= side_len && pos[1] <= width;
    }
    inline bool check() {
        st.reset();
        for (int i = 1; i <= side_len; ++i)
            for (int j = 1; j <= width; ++j)
                for (int mv = 0; mv < 4; ++mv) {
                    const int ni = i + mvs[mv][0];
                    const int nj = j + mvs[mv][1];
                    if (mp[i][j] == mp[ni][nj] && posValid({ ni, nj }) && mp[i][j] != '0')
                        st.merge({ i,j }, { ni,nj });
                }
        bool rtn = false;
        for (int i = 1; i <= side_len; ++i)
            for (int j = 1; j <= width; ++j)
                if (st.getSize(st.find({ i,j })) >= k && mp[i][j] != '0')
                    mp[i][j] = '0', rtn = true;
        return rtn;
    }
    inline void fallGrid(const vector<int> pos) {
        for (int i = pos[0]; i <= side_len; ++i)
            if (mp[i][pos[1]] == '0')
                swap(mp[i][pos[1]], mp[i - 1][pos[1]]);
    }
    inline void fall() {
        for (int i = side_len; i > 1; --i)
            for (int j = 1; j <= width; ++j)
                if (mp[i][j] == '0')
                    fallGrid({ i, j });
    }
}mp;

inline void UnionSet::reset() {
    for (int x = 1; x <= mp.side_len; ++x)
        for (int y = 1; y <= mp.width; ++y)
            fa[x][y] = { x,y }, sz[x][y] = 1;
}
vector<int> UnionSet::find(const vector<int> x) {
    if (x.size() != 2)return vector<int>();
    return fa[x[0]][x[1]] == x ? x : fa[x[0]][x[1]] = find(fa[x[0]][x[1]]);
}
inline void UnionSet::merge(const vector<int> a, const vector<int> b) {
    if (a.size() != 2)cout << "what";
    if (b.size() != 2)cout << "what";
    if (find(a) == find(b)) return;
    sz[find(b)[0]][find(b)[1]] += sz[find(a)[0]][find(a)[1]];
    fa[find(a)[0]][find(a)[1]] = find(b);
}
inline int UnionSet::getSize(const vector<int> x) {
    return sz[x[0]][x[1]];
}

inline void simulate() {
    while (mp.check())
        mp.fall();
}

int main() {
    #ifdef FIO
    constexpr char *READ_FILE_NAME = "mooyomooyo.in";
    constexpr char *WRITE_FILE_NAME = "mooyomooyo.out";
    FILE *READ_FILE = freopen(READ_FILE_NAME, "r", stdin);
    FILE *WRITE_FILE = freopen(WRITE_FILE_NAME, "w", stdout);
    #endif
    
    #ifdef TEST
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    #endif

    // type in your program here
    mp.input();
    simulate();
    mp.print();

    #ifndef TEST
    while (true);
    #endif

    return 0;
}