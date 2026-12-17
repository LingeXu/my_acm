#include <bits/stdc++.h>
using namespace std;
int n;
int main() {
    cin >> n;
    int num = n;
    for(int i = 1; i < n; i++) {
        cout << "? ";
        for(int j = 0; j < n - 1; j++) 
            cout << i << ' ';
        cout << n << endl;
        int resp;
        cin >> resp;
        if(resp != 0) {
            num = i;
            break;
        }
    }
    vector<int> ans(n);
    ans[n - 1] = num;
    for(int i = n; i >= 1; i--) {
        if(i == num)    continue;
        cout << "? ";
        for(int j = 0; j < n; j++) {
            if(j == n - 1)  cout << i << endl;
            else    cout << num << ' ';
        }
        int resp;
        cin >> resp;
        ans[resp - 1] = i;
    }
    cout << "! ";
    for(int i : ans)
        cout << i << ' ';
    return 0;
}