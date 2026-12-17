// Make Bipartite 2  https://atcoder.jp/contests/abc282/tasks/abc282_d
// 開始 2026-12-18 06:16:42 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

struct UnionFind {
    vector<int> p;  // 根なら -(サイズ)、それ以外は親
    UnionFind(int n) : p(n, -1) {}
    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    bool same(int x, int y) { return find(x) == find(y); }
    int size(int x) { return -p[find(x)]; }
    bool unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (p[x] > p[y]) swap(x, y);  // 大きい方に小さい方をつなぐ
        p[x] += p[y];
        p[y] = x;
        return true;
    }
    vector<vector<int>> groups() {  // 連結成分ごとの頂点リスト (根の番号順)
        vector<vector<int>> g(p.size());
        rep(i, p.size()) g[find(i)].push_back(i);
        erase_if(g, [](auto& v) { return v.empty(); });
        return g;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);
    
    // Gが二部グラフでないならば、この操作後のグラフは二部グラフにならない (答えは0)
    // Gが二部グラフであるとき, 頂点に色 (0,1) をつけて、0同士、1同士の数を数える (a,b)
    // a * b - すでにある辺
    // グラフが内部的に複数グラフ持ってる可能性がある
    // 別のグラフに対しては任意に辺が貼れる
    // すでに処理済のグラフの頂点数 x 今回追加するグラフの頂点数 を足しながら数え上げればよい
    // union find でグラフを分離して部分グラフについて処理していけばよい

    ll n,m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    UnionFind uf(n);
    rep(i,m) {
        int u, v;
        cin >> u >> v;
        u--,v--;
        g[u].push_back(v);
        g[v].push_back(u);
        uf.unite(u, v);
    }

    bool ok = true;
    vector<int> color(n, -1);
    vector<bool> seen(n, false);
    auto dfs = [&](this auto&& dfs, int v, int c) -> void {
        if (seen[v]) {
            if (c != color[v]) {
                ok = false;
                return;
            }
            return;
        }

        seen[v] = true;
        color[v] = c;
        for (int u : g[v]) {
            dfs(u, c ^ 1);
        }
    };

    ll ans = 0;
    ll done = 0;
    for (auto group: uf.groups()) {
        dfs(group[0], 0);
        ll a = 0, b = 0;
        for (int v : group) {
            if (color[v] == 0) a++;
            else b++;
        }
        ans += done * (a + b) + a * b;
        done += a + b;
    }
    for (int i = 0; i < n; i++) {
        for (int j : g[i]) {
            if (i < j && color[i] != color[j]) {
                ans--;
            }
        }
    }
    if (!ok) ans = 0;
    cout << ans << endl;

    return 0;
}
