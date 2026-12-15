// High Average Segments  https://atcoder.jp/contests/abc488/tasks/abc488_e
// 開始 2026-12-12 22:22:58 JST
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

    ll n, k;
    cin >> n >> k;
    vector<ll> a(n);
    rep(i,n) cin >> a[i];

    vector<ll> s(n+1);
    rep(i, n) s[i+1] = s[i] + a[i];

    ll lo = 1;
    ll hi = 1LL << 60;
    while (hi-lo > 1) {
        ll x = (hi - lo) / 2 + lo;
    }
    
    return 0;
}
