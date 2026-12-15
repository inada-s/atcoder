// AB  https://atcoder.jp/contests/abc488/tasks/abc488_a
// 開始 2026-12-12 21:00:05 JST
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

    string s,t,u;
    cin >> s >> t >> u;
    
    if (s.contains(u[0]) && t.contains(u[1])) cout << "Yes" << endl;
    else cout << "No" << endl;
    
    return 0;
}
