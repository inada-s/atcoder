// Marking  https://atcoder.jp/contests/abc290/tasks/abc290_d
// 開始 2026-12-19 07:35:56 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    ll t, n, d, k;
    cin >> t;
    while (t--) {
        cin >> n >> d >> k;
        ll g = gcd(n, d);
        ll m = n / g;
        k--;
        cout << ((k / m) + (k % m) * d) % n << '\n';
    }
    return 0;
}
