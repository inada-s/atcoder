// $name$  $url$
// 開始 $date$ $time$ JST
// コードスニペット https://github.com/inada-s/atcoder/blob/main/.vscode/cp.code-snippets
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define endl '\n'

void naive(istream& cin, ostream& cout) {
}

void solve(istream& cin, ostream& cout) {
    $CURSOR_PLACEHOLDER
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
