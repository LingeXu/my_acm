#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, a, b, n, m;
void solve() {
    cin >> a >> b >> n >> m;
    vector< pair<int, int> > c(n);
    for(auto &[x, y] : c)
        cin >> x >> y;
    vector<int> ord_x(n), ord_y(n);
    iota(ord_x.begin(), ord_x.end(), 0);
    sort(ord_x.begin(), ord_x.end(), [&](int &x, int &y){return c[x].first < c[y].first;});
    iota(ord_y.begin(), ord_y.end(), 0);
    sort(ord_y.begin(), ord_y.end(), [&](int &x, int &y){return c[x].second < c[y].second;});

    /*for(int i : ord_x)
        cout << i << ' ';
    cout << '\n';
    for(int i : ord_y)
        cout << i << ' ';
    cout << '\n';*/

    int x_l = 1, x_r = a, y_l = 1, y_r = b;
    int x_ptr_l = 0, x_ptr_r = n - 1, y_ptr_l = 0, y_ptr_r = n - 1;
    vector<int> p(2);
    vector<char> ok(n);
    for(int i = 0; i < m; i++) {
        char s;
        int k;
        cin >> s >> k;
        if(s == 'U') {
            x_l += k;
            while(x_ptr_l < n && c[ord_x[x_ptr_l]].first < x_l) {
                if(ok[ord_x[x_ptr_l]] == 0) {
                    p[i % 2]++;
                    ok[ord_x[x_ptr_l]] = 1;
                }
                x_ptr_l++;
            }
        }
        else if(s == 'D') {
            x_r -= k;
            while(x_ptr_r >= 0 && c[ord_x[x_ptr_r]].first > x_r) {
                if(ok[ord_x[x_ptr_r]] == 0) {
                    p[i % 2]++;
                    ok[ord_x[x_ptr_r]] = 1;
                }
                x_ptr_r--;
            }
        }
        else if(s == 'L') {
            y_l += k;
            while(y_ptr_l < n && c[ord_y[y_ptr_l]].second < y_l) {
                if(ok[ord_y[y_ptr_l]] == 0) {
                    p[i % 2]++;
                    ok[ord_y[y_ptr_l]] = 1;
                }
                y_ptr_l++;
            }
        }
        else if(s == 'R') {
            y_r -= k;
            while(y_ptr_r >= 0 && c[ord_y[y_ptr_r]].second > y_r) {
                if(ok[ord_y[y_ptr_r]] == 0) {
                    p[i % 2]++;
                    ok[ord_y[y_ptr_r]] = 1;
                }
                y_ptr_r--;
            }
        }
    }

    //cout << x_ptr_l << ' ' << x_ptr_r << ' ' << y_ptr_l << ' ' << y_ptr_r << '\n';

    cout << p[0] << ' ' << p[1] << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}