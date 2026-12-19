// Repeated Sequence  https://atcoder.jp/contests/abc384/tasks/abc384_d
// 開始 2026-12-19 11:26:37 JST
// コードスニペット https://github.com/inada-s/atcoder/blob/main/.vscode/cp.code-snippets
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    ll n, s; cin >> n >> s;
    vector<ll> a(n);
    rep(i, n) cin >> a[i];

    auto f = [&]() {
        ll sum = 0;
        int l = 0;
        rep(r, 2 * n) {
            sum += a[r%n];
            while (s < sum) {
                sum -= a[l%n];
                l++;
            }
            if (sum == s) {
                return true;
            }
        }
        return false;
    };

    auto g = [&]() {
        set<ll> setl, setr;
        setl.insert(0), setr.insert(0);
        ll x = 0;
        for (int i = 0; i < n; i++) {
            x += a[i];
            setl.insert(x);
        }
        x = 0;
        for (int i = 0; i < n; i++) {
            x += a[n-1-i];
            setr.insert(x);
        }
        ll acc = accumulate(a.begin(), a.end(), 0LL);
        ll k = s / acc;
        for (ll v : setl) {
            rep (r, 2) {
                ll m = v + acc * (k-r);
                if (setr.contains(s - m)) {
                    return true;
                }
            }
        }
        return false;
    };

    cout << (f() || g() ? "Yes" : "No") << '\n';
    
    return 0;
}
