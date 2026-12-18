// GCD on Blackboard  https://atcoder.jp/contests/abc125/tasks/abc125_c
// 開始 2026-12-19 08:02:21 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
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

    vector<ll> L(n), R(n);
    L[0] = a[0];
    R[n-1] = a[n-1];
    for (int i = 1; i < n; i++) {
        L[i] = gcd(L[i - 1], a[i]);
    }
    for (int i = n-2; i >= 0; i--) {
        R[i] = gcd(R[i+1], a[i]);
    }
    ll ans = 1;
    rep(i, n) {
        if (i == 0) {
            ans = max(ans, R[1]);
        } else if (i == n - 1) {
            ans = max(ans, L[n - 2]);
        } else {
            ans = max(ans, gcd(L[i-1], R[i+1]));
        }
    }
    cout << ans << endl;

    return 0;
}
