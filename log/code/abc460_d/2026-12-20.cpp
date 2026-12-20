// Repeatedly Repainting  https://atcoder.jp/contests/abc460/tasks/abc460_d
// 開始 2026-12-20 15:25:08 JST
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

    ll h, w;
    cin >> h >> w;

    auto f = [&](const vector<string>& s, vector<string>& t, const set<pair<int,int>>& points) {
        set<pair<int,int>> ret;
        for (auto [i, j] : points) {
            if (s[i][j] == '.') {
                bool flg = false;
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (di == 0 && dj == 0) continue;
                        int ni = i + di;
                        int nj = j + dj;
                        if (0 <= ni && ni < h && 0 <= nj && nj < w) {
                            if (s[ni][nj] == '#') {
                                flg = true;
                                break;
                            }
                        }
                    }
                }
                if (t[i][j] == '.' && flg) {
                    ret.emplace(i, j);
                }
                t[i][j] = flg ? '#' : '.';
            } else {
                t[i][j] = '.';
            }
        }
        return ret;
    };

    vector<string> s(h);
    rep(i, h) cin >> s[i];
    set<pair<int,int>> ps;
    rep(i, h) rep(j, w) ps.emplace(i, j);
    vector<string> t(h, string(w, '.'));
    auto u = t;
    f(s, t, ps);

    int c = 0;
    while (!ps.empty()) {
        auto updated = f(t, u, ps);
        ps.clear();
        for (auto [i, j] : updated) {
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int ni = i + di;
                    int nj = j + dj;
                    if (0 <= ni && ni < h && 0 <= nj && nj < w) {
                        ps.emplace(ni, nj);
                    }
                }
            }
        }
        swap(t, u);
        c++;
    }

    if (c % 2 == 1) swap(t, u);
    rep(i, h) cout << u[i] << '\n';

    return 0;
}
