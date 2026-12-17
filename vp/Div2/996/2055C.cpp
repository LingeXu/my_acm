#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
string s;
void solve() {
    cin >> n >> m >> s;
    int type;
    if(s[0] == 'D')    type = 1;
    else    type = 2;
    vector< vector<int> > a(n + 1, vector<int> (m + 1));
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            cin >> a[i][j];
    int sum = 0, cur_x, cur_y;
    if(type == 1) {
        for(int i = 1; i <= m; i++)
            sum += a[1][i];
        a[1][1] = -sum;
        cur_x = 2;
        cur_y = 1;
    }
    else {
        for(int i = 1; i <= n; i++)
            sum += a[i][1];
        a[1][1] = -sum;
        cur_x = 1;
        cur_y = 2;
    }
    sum = 0;
    for(int i = 1; i < (int)s.size(); i++) {
        if(s[i] == 'D') {
            int now = 0;
            for(int i = 1; i <= m; i++)
                now += a[cur_x][i];
            a[cur_x][cur_y] = sum - now;
            cur_x++;
        }

        else {
            int now = 0;
            for(int i = 1; i <= n; i++)
                now += a[i][cur_y];
            a[cur_x][cur_y] = sum - now;
            cur_y++;
        }
    }
    int l = 0;
    for(int i = 1; i <= m; i++)
        l += a[n][i];
    a[n][m] = -l;
    for(int i = 1; i <= n;i++) {
        for(int j = 1; j <= m; j++)
            cout << a[i][j] << ' ';
        cout << '\n';
    }
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}