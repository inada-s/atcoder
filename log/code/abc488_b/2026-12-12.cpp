// Abstract  https://atcoder.jp/contests/abc488/tasks/abc488_b
// 開始 2026-12-12 21:01:51 JST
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

    sort(s.begin(),s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    cout << s << endl;
    return 0;
}
