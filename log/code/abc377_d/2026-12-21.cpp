// Many Segments 2  https://atcoder.jp/contests/abc377/tasks/abc377_d
// 開始 2026-12-21 07:36:58 JST
// コードスニペット https://github.com/inada-s/atcoder/blob/main/.vscode/cp.code-snippets
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

void naive(istream& cin, ostream& cout) {
}

void solve(istream& cin, ostream& cout) {
    ll n, m; cin >> n >> m;
    vector<pair<ll,ll>> in(n);
    rep(i,n) cin >> in[i].first >> in[i].second;
    map<ll, set<ll>> im;
    rep(i,n) im[in[i].second].insert(in[i].first);
    ll l = 1;
    ll ans = 0;
    for (ll r = 1; r <= m; ++r) {
        if (im.contains(r)) {
            l = max(l, 1 + *im[r].rbegin());
        }
        if (l <= r) {
            ans += r - l + 1;
        }
    }
    cout << ans << endl;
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
