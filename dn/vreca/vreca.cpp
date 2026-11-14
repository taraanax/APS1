#include <iostream>
#include <algorithm>
#include <vector>
#include <functional>
#include <utility>
#include <numeric>  

using namespace std;

void dodaj(vector<int> &bit, int x) {
    if (x >= bit.size()) return;
    bit[x] += 1;
    x += (x & -x);
    return dodaj(bit, x);
}

void odstrani(vector<int> &bit, int x) {
    if (x >= bit.size()) return;
    bit[x] -= 1;
    x += (x & -x);
    return odstrani(bit, x);
}

long long vsota(vector<int> &bit, int x, long long sum) {
    if (x <= 0) return sum;
    sum += bit[x];
    x -= (x & -x);
    return vsota(bit, x, sum);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> vreca(1000001, 0);
    vector<int> bit(1000001, 0);
    int a, b;
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int s, x;
        cin >> s >> x;
        if (s == 0) {
            if (vreca[x] == 0) continue;
            vreca[x] -= 1;
            odstrani(bit, x);
        }
        else if (s < 0) {
            vreca[x] += 1;
            dodaj(bit, x);
        }
        else if (s > 0) {
            a = min(s, x);
            b = max(s, x);

            sum += vsota(bit, b, 0) - vsota(bit, a - 1, 0);
        }
    }

    cout << sum << '\n';

    return 0;
}