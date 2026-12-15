// Traffic Light  https://atcoder.jp/contests/abc477/tasks/abc477_a
// 開始 2026-12-14 15:58:10 JST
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

    string s = "BYR";
    char c; cin >> c;
    cout << s[(s.find(c) + 1) % 3] << endl;
    return 0;
}
