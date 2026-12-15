// Too Many Requests  https://atcoder.jp/contests/abc429/tasks/abc429_a
// 開始 2026-12-13 13:47:27 JST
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

    int n,m; cin >> n >> m;
    rep(i,n) {
        if (i < m) cout << "OK" << endl;
        else cout << "Too Many Requests" << endl;
    }
    
    return 0;
}
