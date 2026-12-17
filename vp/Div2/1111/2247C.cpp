#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    bool same = true;
    int cnt = 0, cnt2 = 0, cnt3 = 0, cnt4 = 0;
    for(int i = 0; i < n; i++) {
        if(a[i] != b[i]) {
            same = false;
            
        }
        if(a[i] == 1 && b[i] == 0)  cnt++;
        if(a[i] == 1 && b[i] == 1)  cnt2++;
        if(a[i] == 0 && b[i] == 0)  cnt3++;
        if(a[i] == 0 && b[i] == 1)  cnt4++;
    }

    //cout << "cnt = " << cnt << '\n';

    if(same) {
        cout << 0 << '\n';
        return;
    } 
    if(cnt & 1) {
        cout << 1 << '\n';
        return ;
    }
    if(cnt > 0 && cnt % 2 == 0) {
        cout << 2 << '\n';
        return;
    }
    if(cnt2 > 0 && cnt3 > 0) {
        cout << 2 << '\n';
        return;
    }
    cout << -1 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}