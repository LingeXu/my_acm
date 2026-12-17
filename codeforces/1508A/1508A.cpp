#include <bits/stdc++.h>
using namespace std;
int t, n;
string s[3];
void solve() {
    cin >> n >> s[0] >> s[1] >> s[2];
    vector<int> zero, one;
    for(int i = 0; i < 3; i++) {
        int cnt_0 = 0, cnt_1 = 0;
        for(char c : s[i]) {
            if(c == '0')    cnt_0++;
            else    cnt_1++;
        }
        if(cnt_0 >= cnt_1)  zero.push_back(i);
        else    one.push_back(i);
    }
    string a[2];
    char c;
    if((int)zero.size() > (int)one.size()) {
        a[0] = s[zero[0]];
        a[1] = s[zero[1]];
        c = '0';
    }
    else {
        a[0] = s[one[0]];
        a[1] = s[one[1]];
        c = '1';
    }
    vector<int> pos[2];
    for(int i = 0; i < 2; i++) 
        for(int j = 0; j < 2 * n; j++) 
            if(a[i][j] == c)
                pos[i].push_back(j);
    auto out = [&](int x) {
        if(c == '0')
            for(int i = 1; i <= x; i++) 
                cout << '1';
        else
            for(int i = 1; i <= x; i++) 
                cout << '0';
        cout << c;
    };
    for(int i = 0; i < n; i++) {
        int cnt = max(pos[0][i] - (i == 0 ? - 1 : pos[0][i - 1]), pos[1][i] - (i == 0 ? -1 : pos[1][i - 1])) - 1;
        //cout << "i = " << i << ", cnt = " << cnt << '\n';
        out(cnt);
    }
    for(int i = 0; i < 2; i++) 
        cout << a[i].substr(pos[i][n - 1] + 1);
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}