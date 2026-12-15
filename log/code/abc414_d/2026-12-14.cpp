// Transmission Mission  https://atcoder.jp/contests/abc414/tasks/abc414_d
// 開始 2026-12-14 02:11:07 JST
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
    ll n, m; cin >> n >> m;
    vector<ll> x(n);
    rep(i,n) cin >> x[i];
    sort(x.begin(), x.end());
    deque<ll> d(n-1);
    rep(i,n-1) d[i] = x[i+1] - x[i];
    sort(d.rbegin(), d.rend());
    ll sumc = accumulate(d.begin(), d.begin() + m-1, 0LL);
    ll sum = x.back() - x.front();
    cout << sum - sumc << endl;
    return 0;
}
