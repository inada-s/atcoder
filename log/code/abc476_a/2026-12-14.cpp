// Appender  https://atcoder.jp/contests/abc476/tasks/abc476_a
// 開始 2026-12-14 09:54:51 JST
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
    if (s.back() == 'e') cout << s << "r" << endl;
    else cout << s << "er" << endl;

    return 0;
}
