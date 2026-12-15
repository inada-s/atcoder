// Odd One Subsequence  https://atcoder.jp/contests/abc429/tasks/abc429_c
// 開始 2026-12-13 13:50:32 JST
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
    rep(i, n) cin >> a[i];
    map<ll, ll> m1, m2;
    rep(i, n) m1[a[i]]++;
    ll ans = 0;
    rep(i, n) {
        if (m2[a[i]] >= 1) {
            ll k = m2[a[i]];
            ll r = (n - m1[a[i]]);
            ans += k * r;
        }
        m2[a[i]]++;
    }
    cout << ans << endl;
    return 0;
}
