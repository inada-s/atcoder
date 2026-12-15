// mnclr  https://atcoder.jp/contests/abc475/tasks/abc475_a
// 開始 2026-12-14 07:50:14 JST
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

    string s;
    cin >> s;
    rep(i, s.size()) {
        cout << s[i];
        if (i + 1 != s.size()) cout << "o";
    }
    cout << endl;
    
    return 0;
}
