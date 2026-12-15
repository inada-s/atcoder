// Automat  https://atcoder.jp/contests/abc476/tasks/abc476_d
// 開始 2026-12-14 10:00:52 JST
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

    ll n, m, k;
    cin >> n >> m >> k;
    ll x, y;
    cin >> x >> y;
    vector<ll> a(n), b(m);
    rep(i, n) cin >> a[i];
    rep(i, m) cin >> b[i];
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    vector<ll> sa(n+1), sb(m+1);
    rep(i, n) sa[i+1] = sa[i] + a[i];
    auto f = [&](ll rem) -> int {
        return lower_bound(sa.begin(), sa.end(), rem + 1) - sa.begin() - 1;
    };
    int ans = f(y * k + x);
    rep(u, m) {
        ll z = (b[u] + k - 1) / k;
        y -= z;
        if (y < 0) break;
        x += z * k - b[u];
        ans = max(ans, u + 1 + f(y * k + x));
    }
    cout << ans << endl;
    return 0;
}
