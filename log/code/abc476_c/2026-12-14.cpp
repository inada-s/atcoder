// Third Largest Number  https://atcoder.jp/contests/abc476/tasks/abc476_c
// 開始 2026-12-14 09:57:07 JST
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

    ll n;
    cin >> n;
    vector<ll> a(n);
    rep(i,n) cin >> a[i];
    multiset<ll> s;
    rep(i,2) s.insert(a[i]);
    for(int i = 2; i < n; i++) {
        s.insert(a[i]);
        cout << *next(next(s.rbegin())) << endl;
    }
    return 0;
}
