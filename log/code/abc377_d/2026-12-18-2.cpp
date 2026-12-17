// Many Segments 2  https://atcoder.jp/contests/abc377/tasks/abc377_d
// 開始 2026-12-18 00:55:03 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    ll N, M;
    cin >> N >> M;
    vector<pair<ll,ll>> P(N);
    rep(i,N) cin >> P[i].first >> P[i].second;
    sort(P.begin(), P.end(), [](auto a, auto b) { return a.second < b.second; });

    ll ans = 0;
    ll l = 1;
    int i = 0;
    for (ll r = 1; r <= M; r++) {
        while (i < N && P[i].second <= r) {
            l = max(l, P[i].first + 1);
            i++;
        }
        ans += r - l + 1;
    }
    cout << ans << endl;

    return 0;
}
