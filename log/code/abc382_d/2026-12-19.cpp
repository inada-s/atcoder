// Keep Distance  https://atcoder.jp/contests/abc382/tasks/abc382_d
// 開始 2026-12-19 09:47:15 JST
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

    ll n, m;
    cin >> n >> m;

    vector<ll> max_a(n, m);
    for (int i = n - 2; i >= 0; i--) {
        max_a[i] = max_a[i + 1] - 10;
    }

    vector<vector<ll>> ans;
    vector<ll> v;
    auto dfs = [&](this auto&& dfs) -> void {
        if (v.size() == n) {
            ans.push_back(v);
            return;
        }

        int i = v.size();
        for (int a = i == 0 ? 1 : v.back() + 10; a <= max_a[i]; a++) {
            v.push_back(a);
            dfs();
            v.pop_back();
        }
    };
    dfs();

    cout << ans.size() << endl;
    for (auto& v : ans) {
        rep(i, v.size()) cout << v[i] << (i + 1 < (int)v.size() ? ' ' : '\n');
    }
    return 0;
}
