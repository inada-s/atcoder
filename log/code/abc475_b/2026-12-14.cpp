// Change  https://atcoder.jp/contests/abc475/tasks/abc475_b
// 開始 2026-12-14 07:52:15 JST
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

    ll n; cin >> n;
    vector<ll> a(n);
    rep(i,n) cin >> a[i];

    vector<ll> ans(3);
    rep(i, n) {
        ll k = 0;
        while (k < a[i]) k += 1000;
        ll b = k - a[i];
        ans[0] += b % 10;
        b /= 10;
        ans[1] += b % 10;
        b /= 10;
        ans[2] += b % 10;
    }
    rep(i, ans.size()) cout << ans[i] << (i + 1 < (int)ans.size() ? ' ' : '\n');
    
    return 0;
}
