#include <iostream>
#include <algorithm>
#include <vector>
#include <functional>
#include <utility>
#include <numeric>  

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> vreca(1000001, 0);
    int a, b;
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int s, x;
        cin >> s >> x;
        if (s == 0) {
            if (vreca[x] == 0) continue;
            vreca[x] -= 1;
        }
        else if (s < 0) {
            vreca[x] += 1;
        }
        else if (s > 0) {
            a = min(s, x);
            b = max(s, x);

            int min = reduce(vreca.begin(), vreca.begin() + a);
            int max = reduce(vreca.begin(), vreca.begin() + b + 1);
            
            sum += max - min;
        }
    }

    cout << sum << '\n';

    return 0;
}