#include <bits/stdc++.h>
using namespace std;
#define int long long
int q;
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> q;
    vector<int> a;
    vector<int> P(q + 1);
    while(q--) {
        int op;
        cin >> op;
        if(op == 1) {
            int x;
            cin >> x;
            a.push_back(x);
            P[(int)a.size()] = P[(int)a.size() - 1] + x;
        }
        else {
            int l = 0, r = (int)a.size() - 1, ans = -1;
            while(l <= r) {
                int mid = (l + r) / 2;
                if(a[mid] * (mid + 1) - P[mid] - a.back() <= 0) {
                    ans = mid;
                    l = mid + 1;
                }
                else    r = mid - 1;
            }

            //cout << "ans = " << ans << '\n';

            cout << fixed << setprecision(10) << (double)a.back() - ((double)(P[ans + 1] + a.back()) / (ans + 2)) << '\n';
        }
    }
}