#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    if(n == 1) {
        cout << "! " << 1 << endl;
        return 0;
    }
    if(n == 2) {
        cout << "? " << 1 << endl;
        int resp1;
        cin >> resp1;
        cout << "? " << 2 << endl;
        int resp2;
        cin >> resp2;
        if(resp1 < resp2)   cout << "! " << 1 << endl;
        else    cout << "! " << 2 << endl;
        return 0;
    }
    cout << "? " << n - 1 << endl;
    int resp1;
    cin >> resp1;
    cout << "? " << n << endl;
    int resp2;
    cin >> resp2;
    if(resp1 > resp2) {
        cout << "! " << n << endl;
        return 0;
    }
    int l = 1, r = n - 1, ans = -1;
    while(l <= r) {
        int mid = (l + r) / 2;
        cout << "? " << mid << endl;
        int resp1;
        cin >> resp1;
        cout << "? " << mid + 1 << endl;
        int resp2;
        cin >> resp2;
        if(resp1 < resp2) {
            ans = mid;
            r = mid - 1;
        }
        else    l = mid + 1;
    }
    cout << "! " << ans << endl;
    return 0;
}