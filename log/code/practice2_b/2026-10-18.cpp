// Fenwick Tree  https://atcoder.jp/contests/practice2/tasks/practice2_b
// 開始 2026-10-18 15:21:17 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)  // n-1 から 0 まで
#ifdef LOCAL
#define dump(a) cerr << #a << " = " << (a) << " (L:" << __LINE__ << ")" << endl
#else
#define dump(a)
#endif

struct BIT {
    int n;
    vector<ll> data;
    BIT(int n) : n(n), data(n + 1) {}
    // add v to [i]
    void add(int i, ll v) {
        for (i++; i <= n; i += (i & -i)) data[i] += v;
    }
    // sum of [0, i)
    ll sum(int i) {
        ll s = 0;
        for (; 0 < i; i -= (i & -i)) s += data[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll N, Q;
    cin >> N >> Q;
    vector<ll> A(N);
    rep(i, N) cin >> A[i];

    BIT bit(N);
    rep(i, N) bit.add(i, A[i]);
    rep(q, Q) {
        ll t, l, r;
        cin >> t >> l >> r;
        if (t == 0) bit.add(l, r);
        else cout << bit.sum(r) - bit.sum(l) << endl;
    }

    return 0;
}
