// Sowing Stones  https://atcoder.jp/contests/abc379/tasks/abc379_c
// 開始 2026-12-19 10:29:41 JST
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

    // mこの区間でシミュレーション
    // まずは達成可能かのシミュレーションをする
    // x[i]にいるときに 石がk[i]こあったとする
    // x[j]-x[i] には
    // x[i] から x[j] に行くときには x[i] 時点での石の余っている数をnことして
    ll n, m; cin >> n >> m;
    vector<pair<ll,ll>> p(m);
    rep(i, m) cin >> p[i].first;
    rep(i, m) cin >> p[i].second;
    sort(p.begin(), p.end());

    ll sum = 0;
    rep(i, m) sum += p[i].second;
    if (sum != n) {
        cout << -1 << endl;
        return 0;
    }

    if (p[0].first != 1) {
        cout << -1 << endl;
        return 0;
    }

    ll ans = 0;
    ll stone = p[0].second-1;
    for (int i = 1; i < m; i++) {
        ll use = p[i].first - p[i - 1].first - 1;
        ll unuse = stone - use;
        stone -= use;
        if (stone < 0) {
            cout << -1 << endl;
            return 0;
        }
        ans += unuse * (p[i].first - p[i-1].first) + use * (use+1) / 2;
        stone += p[i].second - 1;
    }

    if (p[m - 1].first != n) {
        ll use = n - p[m - 1].first;
        stone -= use;
        if (stone < 0) {
            cout << -1 << endl;
            return 0;
        }
        ans += use * (use+1) / 2;
    }
    cout << ans << endl;
    return 0;
}
