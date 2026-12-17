#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    cout << "1 " << '1' << endl;
    int resp1;
    cin >> resp1;
    cout << "1 " << "11" << endl;
    int resp2;
    cin >> resp2;
    int diff = resp1 - resp2;
    cout << "1 " << "10" << endl;
    int resp3;
    cin >> resp3;
    if(resp3 == diff)  cout << "0 " << n << ' ' << 0 << endl;
    else     cout << "0 " << n << ' ' << 1 << endl;
    int jury;
    cin >> jury;
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}