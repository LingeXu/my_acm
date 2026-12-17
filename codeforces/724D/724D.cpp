#include <bits/stdc++.h>
using namespace std;
int m;
string s;
void solve() {
    cin >> m >> s;
    int n = s.size(), idx;
    char c;
    vector<int> Cnt(26);
    for(int i = 0; i < 26; i++) {
        bool ok = true;
        for(int j = 0; j < n; ) {
            if(s[j] - 'a' <= i) {
                j++;
                continue;
            }
            int k = j;
            while(k < n && s[k] - 'a' > i) {
                k++;
                if(k - j >= m) {
                    ok = false;
                    break;
                }
            }
            if(!ok)
                break;
            j = k;
        }
        if(ok) {
            idx = i;
            c = 'a' + i;
            break;
        }
    }

    //cout << "c = " << c << '\n';

    vector<int> pre(n, -1);
    for(int i = 0; i < n; i++) {
        Cnt[s[i] - 'a']++;
        if(s[i] == c)   pre[i] = i;
        else    pre[i] = (i == 0 ? -1 : pre[i - 1]);
    }
    int cnt = 0;
    for(int i = 0; i < n; ) {
        if(s[i] - 'a' < idx) {
            i++;
            continue;
        }
        int j = i;
        while(j < n && s[j] - 'a' >= idx)   j++;
        int l = i;
        while(l + m <= j) {
            int p = pre[l + m - 1];
            cnt++;
            l = p + 1;
        }
        i = j;
    }
    for(int i = 0; i < idx; i++) {
        char ch = 'a' + i;
        for(int j = 0; j < Cnt[i]; j++)
            cout << ch;
    }
    for(int i = 0; i < cnt; i++)
        cout << c;
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    //cin >> t;
    //while(t--)  
    solve();
    return 0;
}