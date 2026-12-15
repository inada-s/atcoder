// Robot Customize  https://atcoder.jp/contests/abc431/tasks/abc431_d
// 開始 2026-12-14 06:48:14 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)

template <class T> bool chmax(T& a, const T& b) { return a < b ? (a = b, true) : false; }
template <class T> bool chmin(T& a, const T& b) { return b < a ? (a = b, true) : false; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    ll n; cin >> n;
    vector<ll> w(n), h(n), b(n);
    rep(i,n) cin >> w[i] >> h[i] >> b[i];

    ll sumw = accumulate(w.begin(), w.end(), 0LL);
    ll sumb = accumulate(b.begin(), b.end(), 0LL);
    vector<vector<ll>> dp(2, vector<ll>(sumw + 2, 0));
    rep(i, 2) dp[i][sumw] = sumb;
    rep(i, n){
        dp[(i + 1) & 1] = dp[i & 1];
        rep(x, sumw + 1) {
            if (0 <= x - 2 * w[i]) {
                chmax(dp[(i + 1) & 1][x - 2 * w[i]], dp[i & 1][x] - b[i] + h[i]);
            }
        }
    }

    ll ans = 0;
    rep(x, sumw + 1) { ans = max(ans, dp[n & 1][x]); }
    cout << ans << endl;
    return 0;
}
