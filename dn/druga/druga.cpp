#include <iostream>
#include <queue>
#include <vector>
#include <climits>

using namespace std;

using VVII = vector<vector<pair<int, int>>>;

priority_queue<
    pair<long long, int>,
    vector<pair<long long, int>>,
    greater<pair<long long, int>>
> pq;

VVII read_graph(int &n, int &m) {
    VVII adj(n);
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
        adj[b].push_back({a, c});
    }
    return adj;
}

int main () {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    VVII adj (n);
    adj = read_graph(n, m);

    const long long INF = LLONG_MAX;
    vector<long long> dist(n, INF);

    dist[0] = 0;
    pq.push({0 , 0});

    pair<long long, int> u = {0, 0};
    while (!pq.empty()) {
        u = pq.top();
        pq.pop();
        if(u.first != dist[u.second]) continue;

        for(int i = 0; i < adj[u.second].size(); i++) {
            auto [v, w] = adj[u.second][i];
            if (w + u.first < dist[v]) {
                dist[v] = w + u.first;
                pq.push({dist[v], v});
            }
        }
    }
    
    cout << dist[n-1] << '\n';

    return 0;
}