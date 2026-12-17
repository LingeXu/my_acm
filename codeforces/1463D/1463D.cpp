#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b;
    for(int &x : a)
        cin >> x;
    sort(a.begin(), a.end());
    for(int i = 1; i < a[0]; i++)
        b.push_back(i);
    for(int i = 1; i < n; i++) 
        for(int j = a[i - 1] + 1; j < a[i]; j++)
            b.push_back(j);
    for(int i = a[n - 1] + 1; i <= 2 * n; i++)
        b.push_back(i);
    int i = 0, j = 0, l = 0;
    while(i < n && j < n) {
        while(j < n && a[i] > b[j])  j++;
        if(j < n)   l++;
        i++;
        j++;
    }

    //cout << "l = " << l << '\n';

    i = n - 1, j = n - 1;
    int r = n;
    while(i >= 0 && j >= 0) {
        while(j >= 0 && a[i] < b[j])    j--;
        if(j >= 0)  r--;
        i--;
        j--;
    }

    //cout << "r = " << r << '\n';

    cout << l - r + 1 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}