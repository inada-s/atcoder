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
    vector<string> s(h);
    rep(i, h) cin >> s[i];
    auto t = s;

    int n = 0;
    rep(i, h) rep(j, w) {
        n += (s[i][j] == '#');
    }
    if (w * h == n) {
        rep(i, h) rep(j, w) {
            s[i][j] = '.';
        }
    }

    bool update = true;
    int cnt = 0;
    while (true) {
        update = false;

        rep(i, h) rep(j, w) {
            if (s[i][j] == '.') {
                int black = 0;
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (di == 0 && dj == 0) continue;
                        int ni = i + di;
                        int nj = j + dj;
                        if (0 <= ni && ni < h && 0 <= nj && nj < w) {
                            if (s[ni][nj] == '#') {
                                black++;
                                break;
                            }
                        }
                    }
                }
                if (black && t[i][j] != '#') {
                    t[i][j] = '#';
                    update = true;
                }
            } else if (t[i][j] != '.') {
                t[i][j] = '.';
                update = true;
            }
        }

        swap(s, t);
        if (!update) {
            if (cnt % 2 == 0) s = t;
            break;
        }
        cnt++;
    }

    rep(i, h) cout << s[i] << '\n';

    return 0;
}
