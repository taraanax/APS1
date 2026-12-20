#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using VVI = vector<vector<int>>;

void najkrajsa(VVI& d, int n){
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (i == k) continue;

            int dik = d[i][k];

            for (int j = i + 1; j < n; j++) {
                if (j == k) continue;

                int nova = dik + d[k][j];

                if (nova < d[i][j]) {
                    d[i][j] = nova;
                    d[j][i] = nova;
                }
            }
        }
    }

    return;
}

int skrajsaj(VVI& d, int n, int x, int y, int z, const vector<int>& do_x, const vector<int>& do_y){
    int premer = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {

            int nova = min(d[i][j],
                min(do_x[i] + z + do_y[j],
                    do_y[i] + z + do_x[j]));

            d[i][j] = nova;
            d[j][i] = nova;

            premer = max(premer, nova);
        }
    }

    return premer;
}

int premer (VVI& d, int n) {
    int najvecji = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            najvecji = max(najvecji, d[i][j]);
        }
    }

    return najvecji;
}

int main () {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    VVI razdalje(n, vector<int>(n));
    int v;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> v;
            razdalje [i][j] = v;
        }
    }

    najkrajsa(razdalje, n);

    int og_premer = premer(razdalje, n);
    cout << og_premer << '\n';

    int x, y, z;
    vector<int> do_x(n);
    vector<int> do_y(n);
    vector<int> nove(k);
    int resitev;
    for (int i = 0; i < k; i++) {
        cin >> x >> y >> z;
        x--;
        y--;

        for (int i = 0; i < n; i++) {
            do_x[i] = razdalje[i][x];
            do_y[i] = razdalje[i][y];
        }
        
        resitev = skrajsaj(razdalje, n, x, y, z, do_x, do_y);
        cout << resitev << '\n';
    }

    return 0;
}