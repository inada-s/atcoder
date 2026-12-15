// Hidden Weights  https://atcoder.jp/contests/abc373/tasks/abc373_d
// 開始 2026-12-14 05:13:07 JST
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

    // 適当な頂点からスタートして伝搬していく
    // 未使用の頂点がなくなるまで繰り返す

    ll n, m; cin >> n >> m;
    vector<vector<pair<int, ll>>> g(n);
    rep(i, m) {
        ll u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, -w);
    }

    set<int> used;
    vector<ll> ans(n);
    rep(i, n) {
        if (used.contains(i)) continue;
        ans[i] = 0;
        used.insert(i);
        stack<int> q;
        q.push(i);
        while(!q.empty()) {
            int u = q.top(); q.pop();
            for (auto [v, w] : g[u]) {
                if (!used.contains(v)) {
                    used.insert(v);
                    ans[v] = ans[u] + w;
                    q.push(v);
                }
            }
        }
    }

    rep(i, ans.size()) cout << ans[i] << (i + 1 < (int)ans.size() ? ' ' : '\n');
    return 0;
}
