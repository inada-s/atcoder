// Wannabe Zombie  https://atcoder.jp/contests/abc482/tasks/abc482_d
// 開始 2026-12-15 06:28:19 JST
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
    vector<ll> x(n);
    rep(i,n) cin >> x[i];
    rep(i,n) {
        ll dL = x[i] - x[0];
        ll dR = x[n - 1] - x[i];
        ll dl = i == 0 ? 0 : x[i] - x[i - 1];
        ll dr = i == n - 1 ? 0 : x[i + 1] - x[i];
        cout << min(max((dl+dR)/2, dL/2), max((dr+dL)/2, dR/2)) << '\n';
    }

    return 0;
}
