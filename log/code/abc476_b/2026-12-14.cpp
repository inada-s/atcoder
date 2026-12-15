// Wild Card  https://atcoder.jp/contests/abc476/tasks/abc476_b
// 開始 2026-12-14 09:55:52 JST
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

    ll n;
    string s, t;
    cin >> n >> s >> t;

    rep(i, n) {
        if (s[i] == t[i] || t[i] == '*') continue;
        cout << "No" << endl;
        return 0;
    }

    cout << "Yes" << endl;
    return 0;
}
