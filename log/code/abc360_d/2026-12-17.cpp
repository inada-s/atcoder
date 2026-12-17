// Ghost Ants  https://atcoder.jp/contests/abc360/tasks/abc360_d
// 開始 2026-12-17 21:58:43 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    // すれ違う条件
    // i, j (i < j) であって
    // - S[i] == 1, S[j] == 0 かつ
    // - X[i] < X[j] かつ
    // - X[j] - X[i] <= 2*T
    // 単純にすべてのi, j を調べると O(N^2) で間に合わない
    // 何かしらでソートしておいて条件を満たす相手側をlogオーダーで見つけれるとよさそう
    // L を S[i] == 0 の X座標
    // R を S[i] == 1 の X座標
    // それぞれソートしておく
    // R[i] < L[j]
    // L[j] - R[i] <= 2*T -> L[i] <= 2 * T + R[i]
    // lower_bound(L.begin(), L.end(), 2*T + R[i] + 1) - lower_bound(L.begin(), L.end(), R[i]);
    // で求まりそう

    ll N, T;
    cin >> N >> T;
    string S;
    cin >> S;
    vector<ll> X(N);
    rep(i, N) cin >> X[i];

    vector<ll> L, R;
    rep(i, N) {
        if (S[i] == '0') L.push_back(X[i]);
        else R.push_back(X[i]);
    }
    sort(L.begin(), L.end());
    sort(R.begin(), R.end());

    ll ans = 0;
    rep(i, R.size()) {
        ans += lower_bound(L.begin(), L.end(), 2*T + R[i] + 1) - lower_bound(L.begin(), L.end(), R[i]);
    }
    cout << ans << endl;

    return 0;
}
