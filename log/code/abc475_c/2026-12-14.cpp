// Walk the Line  https://atcoder.jp/contests/abc475/tasks/abc475_c
// 開始 2026-12-14 07:59:08 JST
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

    ll n,s,l;
    cin >> n >> s >> l;
    s--;
    vector<ll> a(n - 1);
    rep(i, n - 1) cin >> a[i];

    // k回右に進んだ後スタートに戻ってから 左に進んで終わる
    // k回左に進んだ後スタートに戻ってから 右に進んで終わる
    // を k=0~n まで試す
    // 折り返すコストは区間の和を求めればいいから累積和で

    vector<ll> S(n);
    rep(i, n - 1) S[i+1] = S[i] + a[i];

    ll ans = 0;
    rep(k, n) {
        if (s + k < n) {
            ll rem = l - 2 * (S[s + k] - S[s]);
            if (0 < rem) {
                ll lo = 0;
                ll hi = n;
                while (hi-lo > 1) {
                    ll md = (hi - lo) / 2 + lo;
                    if (0 <= s - md && S[s] - S[s - md] <= rem) {
                        lo = md;
                    } else {
                        hi = md;
                    }
                }
                ans = max(ans, k + lo);
            }
        }
        if (0 <= s - k) {
            ll rem = l - 2 * (S[s] - S[s - k]);
            if (0 < rem) {
                ll lo = 0;
                ll hi = n;
                while (hi-lo > 1) {
                    ll md = (hi - lo) / 2 + lo;
                    if (s + md < n && S[s + md] - S[s] <= rem) {
                        lo = md;
                    } else {
                        hi = md;
                    }
                }
                ans = max(ans, k + lo);
            }
        }
    }

    cout << ans + 1 << endl;
    return 0;
}
