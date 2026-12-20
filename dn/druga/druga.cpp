#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

using VVII = vector<vector<pair<int, int>>>;
using PQ = priority_queue<
    pair<long long, int>,
    vector<pair<long long, int>>,
    greater<pair<long long, int>>
>;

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

void dijkstra(PQ& pq, vector<long long>& dist, VVII& adj, vector<int>& parent) {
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
                parent[v] = u.second;
            }
        }
    }

    return;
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
    vector<int> parent(n, -1);
    PQ pq;

    int curr = n - 1;
    vector<int> pot;

    dijkstra(pq, dist, adj, parent);

    while (curr != -1) {
        pot.push_back(curr);
        curr = parent[curr];
    }

    reverse(pot.begin(), pot.end());

    long long resitev = LLONG_MAX;
    for (int i = 0; i < pot.size() - 1; i++) {
        int a = pot[i];
        int b = pot[i + 1];
        int d = 0;
        for (int i = 0; i < adj[a].size(); i++) {
            if (adj[a][i].first == b) {
                d = adj[a][i].second;
            } else continue;
        }

        adj[a].erase(remove_if(adj[a].begin(), adj[a].end(),
            [b](const pair<int,int>& e) {
                return e.first == b;
        }), adj[a].end());
        adj[b].erase(remove_if(adj[b].begin(), adj[b].end(),
            [a](const pair<int,int>& e) {
                return e.first == a;
        }), adj[b].end());

        pq = PQ{};
        dist.assign(dist.size(), LLONG_MAX);
        parent.assign(parent.size(), -1);
        dijkstra(pq, dist, adj, parent);

        adj[a].push_back({b, d});
        adj[b].push_back({a, d});

        if (dist[n-1] < resitev) resitev = dist[n-1];
    }

    if (resitev == LLONG_MAX) cout << -1 << '\n';
    else cout << resitev << '\n';

    return 0;
}