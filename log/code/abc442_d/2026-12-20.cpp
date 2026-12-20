// Swap and Range Sum  https://atcoder.jp/contests/abc442/tasks/abc442_d
// 開始 2026-12-20 15:16:59 JST
// コードスニペット https://github.com/inada-s/atcoder/blob/main/.vscode/cp.code-snippets
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);
    
    ll n, q;
    cin >> n >> q;
    vector<ll> a(n);
    rep(i,n) cin >> a[i];
    vector<ll> s(n+1);
    rep(i,n) s[i+1] = s[i] + a[i];

    while (q--) {
        int t;
        cin >> t;
        if (t==1) {
            int x;
            cin >> x;
            x--;
            s[x + 1] -= a[x];
            s[x + 2] -= a[x] + a[x + 1];
            swap(a[x], a[x+1]);
            s[x + 1] += a[x];
            s[x + 2] += a[x] + a[x + 1];
        } else {
            int l, r;
            cin >> l >> r;
            l--, r--;
            cout << s[r + 1] - s[l] << '\n';
        }
    }
    
    return 0;
}
