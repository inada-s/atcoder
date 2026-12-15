// N,1  https://atcoder.jp/contests/abc429/tasks/abc429_b
// 開始 2026-12-13 13:48:18 JST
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

    ll n,m; cin >> n >> m;
    vector<ll> a(n);
    rep(i,n) cin >> a[i];
    ll sum = accumulate(a.begin(), a.end(), 0LL);
    sort(a.begin(), a.end());
    if (binary_search(a.begin(), a.end(), sum-m)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }

    return 0;
}
