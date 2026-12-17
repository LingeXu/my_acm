#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    string s(n + 1, ' ');
    int pre = 0;
    vector<int> pos, last(26, -1);
    for(int i = 1; i <= n; i++) {
        cout << "? 2 1 " << i << endl;
        int resp;
        cin >> resp;
        if(resp != pre) {
            cout << "? 1 " << i << endl;
            char c;
            cin >> c; 
            s[i] = c;
            last[c - 'a'] = i;
            pos.push_back(i);
            pre = resp;
        }
        else {
            sort(pos.begin(), pos.end());
            int sz = pos.size();
            int l = 0, r = sz - 1, ans = -1;
            while(l <= r) {
                int mid = (l + r) / 2;
                cout << "? 2 " << pos[mid] << ' ' << i << endl;
                int resp;
                cin >> resp;
                if(resp == sz - mid) {
                    ans = mid;
                    l = mid + 1;
                }
                else    r = mid - 1;
            }
            s[i] = s[pos[ans]];
            auto it = pos.begin() + ans;
            pos.erase(it);
            last[s[i] - 'a'] = i;
            pos.push_back(i);
        }
    }
    cout << "! ";
    for(int i = 1; i <= n; i++)
        cout << s[i];
    cout << endl;
    return 0;
}