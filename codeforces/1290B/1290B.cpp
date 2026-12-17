#include <bits/stdc++.h>
using namespace std;
string s;
int q;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> s >> q;
    int n = s.size();
    vector< vector<int> > cnt(n + 1, vector<int>(26));
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < 26; j++) {
            cnt[i + 1][j] = cnt[i][j];
            if(s[i] - 'a' == j)
                cnt[i + 1][j]++;
        }
    }
    for(int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        if(l == r) {
            cout << "Yes\n";
            continue;
        }
        if(s[l - 1] != s[r - 1]) {
            cout << "Yes\n";
            continue;
        }
        int diff = 0;
        bool ok = false;
        for(int j = 0; j < 26; j++) {
            if(cnt[r][j] != cnt[l - 1][j]) {
                diff++;
                if(diff >= 3)   ok = true;
            }
        }
        cout << (ok ? "Yes" : "No") << '\n';
    }
    return 0;
}