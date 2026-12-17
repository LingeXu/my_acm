#include <bits/stdc++.h>
using namespace std;
int t, n, l, r;
void solve() {
    cin >> n >> l >> r;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    vector<int> b;
    for(int i = 0; i < l; i++)
        b.push_back(a[i]);
    for(int i = r; i < n; i++)
        b.push_back(a[i]);
    //vector<int> c;
    int mn = n + 1, idx = -1;
    for(int i = l; i < r; i++) {
        //c.push_back(a[i]);
        if(a[i] < mn) {
            mn = a[i];
            idx = i;
        }
    }
    if(idx == -1) {
        for(int i : b)
            cout << i << ' ';
        cout << '\n';
        return;
    }
    else {
        int id = b.size();

        for(int i = 0; i < b.size(); i++) {
            if(b[i] < mn)
                cout << b[i] << ' ';
            else {
                id = i;
                break;
            }
        }
        for(int i = idx; i < r; i++)
            cout << a[i] << ' ';
        for(int i = l; i < idx; i++)
            cout << a[i] << ' ';
        for(int i = id; i < b.size(); i++)
            cout << b[i] << ' ';
        cout << '\n';
        return;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}