#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int INF = 1001;

void ujemanje (vector<vector<int>>& st, const string& s, const string& t) {
    for (int j = 0; j <= t.size(); j++) {
        st[s.size()][j] = j;
    }

    for (int i = (int)s.size() - 1; i >= 0; i--) {
        if (s[i] == '*')
            st[i][t.size()] = st[i+1][t.size()];
        else
            st[i][t.size()] = INF;
    }
    
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        if (s[i] == '*') {
            auto& curr = st[i];
            auto& next = st[i+1];

            for (int j = (int)t.size() - 1; j >= 0; j--) {
                curr[j] = min(next[j], curr[j+1]);
            }
        }
        
        else if (s[i] == '?') {
            for (int j = (int)t.size() - 1; j >= 0; j--) {
                st[i][j] = st[i+1][j+1];
            }
        }

        else {
        for (int j = (int)t.size() - 1; j >= 0; j--) {
            if (s[i] == t[j]) st[i][j] = st[i+1][j+1];
            else st[i][j] = INF;
            }  
        }
    }
    return;
}

int main () {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    string s, t;
    for (int i = 0; i < n; i++) {
        int brez = 1;
        cin >> s >> t;

        if (s.find_first_not_of('*') == string::npos) {
            cout << "0 0\n";
            continue;
        }

        vector<vector<int>> st(s.size() + 1, vector<int>(t.size() + 1, INF));
        
        ujemanje (st, s, t);

        for (int j = 0; j < t.size(); j++) {
            if(st[0][j] != INF) {
                cout << j << " " << st[0][j] - 1 << '\n';
                brez = 0;
                break;
            }
        }

        if (brez) cout << -1 << '\n';
    }

    return 0;
}