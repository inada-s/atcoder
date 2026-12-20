// Diagonal Separation  https://atcoder.jp/contests/abc386/tasks/abc386_d
// 開始 2026-12-21 05:39:57 JST
// コードスニペット https://github.com/inada-s/atcoder/blob/main/.vscode/cp.code-snippets
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

void naive(istream& cin, ostream& cout) {
}

void solve(istream& cin, ostream& cout) {
    // 黒に注目する
    // 各行について上から見ていき黒を一番左からどこまで右に伸ばせるかを管理する
    // max_x = min(max_x, 白マスのx座標-1) に更新する
    // max_x < x となる黒ますがあれば失敗

    ll n, m;
    cin >> n >> m;
    map<ll, vector<tuple<ll, char>>> in;
    rep(i,m) {
        ll x, y;
        char c;
        cin >> x >> y >> c;
        x--, y--;
        in[y].emplace_back(x, c);
    }
    for (auto& p: in) {
        sort(p.second.begin(), p.second.end());
    }
    ll max_x = n-1;
    bool ok = true;
    for (auto [y, v]: in) {
        for (auto [x, c]: v) {
            if (c == 'B') {
                if (max_x < x) {
                    ok = false;
                }
            }
            if (c == 'W') {
                max_x = min(max_x, x - 1);
            }
        }
    }
    cout << (ok ? "Yes" : "No") << '\n';
}

void gen(auto rnd, ostream& cout) {
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);
    if (!getenv("STRESS")) {
        solve(cin, cout);
        return 0;
    }
    rep(seed, 1000) {
        mt19937 rng(seed);
        stringstream in, a, b;
        a << fixed << setprecision(15);
        b << fixed << setprecision(15);
        gen([&](ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }, in);
        if (in.str().empty()) {
            cout << "gen is empty\n";
            return 1;
        }
        istringstream in1(in.str()), in2(in.str());
        solve(in1, a);
        naive(in2, b);
        if (a.str() != b.str()) {
            cout << "seed=" << seed << "\n--- in\n" << in.str() << "--- solve\n" << a.str() << "--- naive\n" << b.str();
            return 1;
        }
    }
    cout << "ok\n";
    return 0;
}
