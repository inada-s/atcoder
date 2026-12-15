// Buildings  https://atcoder.jp/contests/abc372/tasks/abc372_d
// 開始 2026-12-14 01:33:47 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    // 右から順にstackに入れていく
    // i番目まで見た時に
    //  while(h[i] > stack.top()) stack.pop()
    //  ans[i] = stack.size(), stack.push(h[i])

    ll n; cin >> n;
    vector<ll> h(n); rep(i,n) cin >> h[i];
    stack<ll> s;
    vector<int> ans(n);
    rrep(i,n) {
        ans[i] = s.size();
        while (!s.empty() && h[i] > s.top()) s.pop();
        s.push(h[i]);
    }
    rep(i, ans.size()) cout << ans[i] << (i + 1 < (int)ans.size() ? ' ' : '\n');
    return 0;
}
