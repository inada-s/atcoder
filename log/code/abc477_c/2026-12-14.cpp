// Range Search Query  https://atcoder.jp/contests/abc477/tasks/abc477_c
// 開始 2026-12-14 16:05:54 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    ll q; cin >> q;
    string s, t;
    cin >> s >> t;

    vector<int> pos;
    rep(i, s.size()) {
        if (s.substr(i, t.size()) == t) {
            pos.push_back(i);
        }
    }

    while(q--) {
        int l, r; cin >> l >> r;
        l--, r--;
        auto it = lower_bound(pos.begin(), pos.end(), l);
        if (it != pos.end() && l <= *it && *it + t.size() - 1 <= r) {
            cout << "Yes" << endl;
        } else {
            cout << "No" << endl;
        }
    }
    
    return 0;
}
