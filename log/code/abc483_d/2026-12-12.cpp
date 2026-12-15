// Glitchy Robot  https://atcoder.jp/contests/abc483/tasks/abc483_d
// 開始 2026-12-12 12:06:48 JST
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);
    ll n; cin >> n;
    vector<ll> a(n);
    rep(i,n) cin >> a[i];

    vector<ll> mn(n), mx(n), cur(n), rmn(n), rmx(n), rcur(n);
    rep(i,n) {
        cur[i] += a[i];
        mn[i] = min(mn[i], cur[i]);
        mx[i] = max(mx[i], cur[i]);
    }
    for (int i = n-1; i >= 0; i--) {
        rcur[i] += a[i];
        rmn[i] = min(rmn[i], rcur[i]);
        rmx[i] = max(rmx[i], rcur[i]);
    }

    ll ans = 0;
    rep(i,n) {
        ll l = min(mn[i], cur[i] + (rmn[i] - rcur[i]));
        ll r = max(mx[i], cur[i] + (rmx[i] - rcur[i]));
        ans = r - l + 1;
    }

    cout << ans << endl;
    return 0;
}
