// Standing Outliers  https://atcoder.jp/contests/abc477/tasks/abc477_b
// 開始 2026-12-14 15:59:20 JST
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

    ll n, d; cin >> n >> d;
    vector<pair<ll,int>> x(n);
    rep(i, n) cin >> x[i].first, x[i].second = i;
    sort(x.begin(), x.end());
    vector<int> ans;
    rep(i, n) {
        bool ok = true;
        if (i+1 < n && x[i+1].first - x[i].first < d) ok = false;
        if (i-1 >= 0 && x[i].first - x[i-1].first < d) ok = false;
        if (ok) ans.push_back(x[i].second + 1);
    }
    cout << ans.size() << endl;
    sort(ans.begin(), ans.end());
    rep(i, ans.size()) cout << ans[i] << (i + 1 < (int)ans.size() ? ' ' : '\n');
    return 0;
}
