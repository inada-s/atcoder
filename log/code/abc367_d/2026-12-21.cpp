// Pedometer  https://atcoder.jp/contests/abc367/tasks/abc367_d
// 開始 2026-12-21 06:14:14 JST
// コードスニペット https://github.com/inada-s/atcoder/blob/main/.vscode/cp.code-snippets
#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

void naive(istream& cin, ostream& cout) {
}

void solve(istream& cin, ostream& cout) {
    // aを２週分考えればよい
    // コーナーケース a[i]が全てmのとき
    // a[i] + a[j] が 2mになるようなケース
    // [l, r] の区間和がmの倍数になる場所を全部探す
    // これは尺取り法でO(n)でできそう
    // いや2mとか3mのことを考えると尺取りできない
    // lを固定して考えよう rを一周分回して累積和を作る
    // 累積和の中でmの倍数の個数が l始まりの区間での答え
    // l+1した時にどうなるか?
    // 累積和のすべての要素からS[l]を引く
    // その後で同様にmの倍数の個数を数えると、l+1始まりの区間での答え
    // 累積和をmod Mで考えると
    // l=0のとき S[0]からS[n-1]の中の0の数が答え
    // l=1のとき S[1]からS[n]の中の -S[l] (modM)の数が答え
    // 累積和mod Mを分布の配列に入れておいて、そこから数を拾えばO(1)で引けそうか
    
    ll n, m; cin >> n >> m;
    vector<ll> a(n);
    rep(i,n) cin >> a[i];
    vector<ll> c(m);
    vector<atcoder::modint> s(n);
    atcoder::modint sum;
    sum.set_mod(m);
    rep(i, n) {
        sum += a[i];
        s[i] = sum;
        c[sum.val()]++;
    }

    ll ans = 0;
    rep(i, n) {
        ans += c[(-s[i]).val()];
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
