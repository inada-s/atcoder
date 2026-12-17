// Divide Interval  https://atcoder.jp/contests/abc349/tasks/abc349_d
// 開始 2026-12-18 06:54:20 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    // L=2^x*a をもとめ 2^x * (a+1) < R を満たすことを確認して
    // ans++, L=2^x * (a+1) として繰り返し
    // L == R で終了
    ll L, R;
    cin >> L >> R;

    vector<pair<ll,ll>> ans;
    while (L < R) {
        for (ll x = 60; x >= 0; x--) {
            if (L % (1LL << x) == 0) {
                ll a = L / (1LL << x);
                if ((1LL << x) * (a + 1) <= R) {
                    ll nL = (1LL << x) * (a + 1);
                    ans.emplace_back(L, nL);
                    L = nL;
                    break;
                }
            }
        }
    }

    cout << ans.size() << endl;
    rep(i, ans.size()) {
        cout << ans[i].first << " " << ans[i].second << "\n";
    }
}
