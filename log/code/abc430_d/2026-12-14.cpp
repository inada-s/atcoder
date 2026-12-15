// Neighbor Distance  https://atcoder.jp/contests/abc430/tasks/abc430_d
// 開始 2026-12-14 05:50:49 JST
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

    // i番目の人が到着し、数直線上に挿入する
    // i番目の人のdを計算する, その左右にいる人のdも更新する
    // dの差分からdの合計は直ちに求まるのでそれをr回繰り返す

    ll n; cin >> n;
    vector<ll> x(n);
    rep(i, n) cin >> x[i];
    map<ll, ll> dist;
    dist[0] = 0;
    ll ans = 0;
    auto f = [&](auto it) {
        ll d = 1LL << 50;
        if (it != dist.begin()) {
            d = min(d, abs(it->first - prev(it)->first));
        }
        if (next(it) != dist.end()) {
            d = min(d, abs(it->first - next(it)->first));
        }
        ll ret = d - it->second;
        it->second = d;
        return ret;
    };
    rep(i, n) {
        auto it = dist.emplace(x[i], 0).first;
        ans += f(it);
        if (it != dist.begin()) ans += f(prev(it));
        if (next(it) != dist.end()) ans += f(next(it));
        cout << ans << '\n';
    }

    return 0;
}
