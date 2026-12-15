// Moving Rooms  https://atcoder.jp/contests/abc488/tasks/abc488_d
#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    int n; cin >> n;
    vector<int> g(n), gg(n);
    rep(i, n) cin >> g[i], g[i]--;
    rep(k, 20) {
        rep(i, n) gg[i] = g[g[i]];
        swap(g, gg);
    }
    vector<int> c(n);
    rep(i, n) c[g[i]]++;
    ll ans = 0;
    rep(i, n) ans += ((ll)c[i] * (c[i]-1)) / 2;
    cout << ans << endl;
    return 0;
}
