#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    int sum = n * (n + 1) / 2;
    cout << "2 1 " << n << endl;
    int resp;
    cin >> resp;
    int sz = resp - sum;
    int l = 1, r = n;
    while(l < r) {
        int mid = (l + r) / 2;
        cout << "1 " << l << ' ' << mid << endl;
        int resp1;
        cin >> resp1;
        cout << "2 " << l << ' ' << mid << endl;
        int resp2;
        cin >> resp2;
        if(resp1 == resp2) 
            l = mid + 1;
        else if(resp2 - resp1 == sz) 
            r = mid;
        else {
            cout << "! " << mid - (resp2 - resp1) + 1 << ' ' << mid - (resp2 - resp1) + sz << endl;
            return;
        }   
    }
    cout << "! " << l << ' ' << l << endl;
    return;
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}