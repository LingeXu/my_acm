#include <bits/stdc++.h>
using namespace std;
int main() {
    string s, t, u;
    cin >> s >> t >> u;
    if(s[0] == u[0] && t[0] == u[1]) {
        cout << "Yes\n";
        return 0;
    }
    if(s[0] == u[0] && t[1] == u[1]) {
        cout << "Yes\n";
        return 0;
    }
    if(s[1] == u[0] && t[0] == u[1]) {
        cout << "Yes\n";
        return 0;
    }
    if(s[1] == u[0] && t[1] == u[1]) {
        cout << "Yes\n";
        return 0;
    }
    cout << "No\n";
    return 0;
}