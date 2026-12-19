// Bomber Mad  https://atcoder.jp/contests/abc472/tasks/abc472_d
// 開始 2026-12-19 13:13:39 JST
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

    ll h, w, k;
    cin >> h >> w >> k;
    vector<string> s(h);
    rep(i,h) cin >> s[i];

    set<int> safe_i, safe_j;
    rep(i,h) if (!s[i].contains('#')) safe_i.insert(i);
    rep(j,w) {
        bool ok = true;
        rep(i,h) if (s[i][j] == '#') ok = false;
        if (ok) safe_j.insert(j);
    }

    const int di[4] = {1, 0, -1, 0}, dj[4] = {0, 1, 0, -1};
    vector<vector<int>> dist(h, vector<int>(w, 1 << 30));
    vector<vector<bool>> seen(h, vector<bool>(w));
    queue<tuple<int, int, int>> q;
    for (int i : safe_i) for (int j : safe_j) {
        q.emplace(0, i, j);
    }
    while (!q.empty()) {
        auto [d, i, j] = q.front(); q.pop();
        if (seen[i][j]) continue;
        seen[i][j] = true;
        dist[i][j] = d;
        rep(r, 4) {
            int ni = i + di[r];
            int nj = j + dj[r];
            if (0 <= ni && ni < h && 0 <= nj && nj < w && s[ni][nj] == '.' && !seen[ni][nj]) {
                q.emplace(d + 1, ni, nj);
            }
        }
    }

    int ans = 0;
    rep(i, h) rep(j, w) if (dist[i][j] <= k) ans++;
    cout << ans << endl;
    
    return 0;
}
