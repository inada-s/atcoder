// M<=ab  https://atcoder.jp/contests/abc296/tasks/abc296_d
// 開始 2026-12-19 08:29:23 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

ll sqrti(ll x) {
    ll r = sqrtl(x);
    while (r * r > x) r++;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    ll n, m;
    cin >> n >> m;

    // aを仮で決めたら a * b >= m  -> b = ceil(m/a)
    // a を 1から sqrt(m)+1まで試せばよい

    ll max_a = min(sqrti(m)+1, n);
    ll inf = 1LL << 60;
    ll ans = inf;
    for (ll a = 1; a <= max_a; a++) {
        ll b = (m+a-1)/a;
        if (a <= b && 0 < b && b <= n) {
            ans = min(ans, a * b);
        }
    }
    if (ans == inf) ans = -1;
    cout << ans << endl;
    return 0;
}
