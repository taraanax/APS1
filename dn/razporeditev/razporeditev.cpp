#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

typedef pair<int,int> PII;
typedef vector<int> VI;
typedef vector<pair<int,int>> VII;
typedef vector<vector<int>> VVI;

//seznam povezav (edge list)
VII read_graph(int &n, int &m) {
    vector<PII> povezave;
    for (int i = 0; i < m; i++) {
        int a,b;
        cin >> a >> b;
        povezave.push_back({a,b});
    }
    return povezave;
}

//seznam sosedov (adjacency list)
VVI adjacency_list(VII &edge_list, int n, bool dir = false) {
    vector<VI> sosedi(n+1);
    for (auto [a,b] : edge_list) {
        sosedi[a].push_back(b);
        if (!dir) sosedi[b].push_back(a);
    }
    return sosedi;
}

//output
void beri(VI &rezultat, int n) {
    if(rezultat[0] == -1) {
        cout << "-1" << '\n';
        return;
    }

    for (int i = 1; i < n+1; i++) {
        cout << rezultat[i] << '\n';
    }
    return;
}
void dfs(VVI &adj, VI &skupine, int i) {
    for (int j = 0; j < adj[i].size(); j++) {
        int x = adj[i][j];
        if(skupine[x] == 0) {
            skupine[x] = 3 - skupine[i];
            dfs(adj, skupine, x);
            if (skupine[0] == -1) return;
        } else if (skupine[x] == skupine[i]) {
            skupine[0] = -1;
            return;
        }
    }

}

VI skupine(VVI &adj, int n) {
    VI skupine(n+1);
    skupine[0] = 0;

    for (int i = 1; i < n + 1; i++) {
        if (skupine[i] == 0) {
            skupine[i] = 1;
            dfs(adj, skupine, i);

            if (skupine[0] == -1) return skupine;
        }
    }
    return skupine;
}

int main () {

    ios::sync_with_stdio;
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<PII> povezave = read_graph(n, m);
    vector<VI> sosedi = adjacency_list(povezave, n);

    VI rezultat = skupine(sosedi, n);

    beri(rezultat, n);

    return 0;
}