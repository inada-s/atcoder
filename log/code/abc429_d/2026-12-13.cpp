// On AtCoder Conference  https://atcoder.jp/contests/abc429/tasks/abc429_d
// 開始 2026-12-13 14:00:30 JST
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

    // 尺取り法で 合計がc以上になる区間を探す
    // その時の和xを合計する
    ll n, m, c;
    cin >> n >> m >> c;
    vector<ll> a(n), b;
    rep(i, n) cin >> a[i];
    map<ll, int> a_cnt, atob;
    map<int, ll> bx;
    rep(i, n) a_cnt[a[i]]++;
    for (auto [a, c]: a_cnt) {
        atob[a] = atob.size();
        bx[b.size()] = a;
        b.push_back(c);
    }

    int r = 0;
    ll sum = b[0], ans = 0;
    auto w = [&](int l) {
        if (l != 0) return bx[l] - bx[l-1];
        return (m - bx[bx.size() - 1]) + bx[0];
    };
    rep(l, b.size()) {
        while (sum < c) {
            r = (r + 1) % b.size();
            sum += b[r];
        }
        ans += w(l) * sum;
        sum -= b[l];
    }
    cout << ans << endl;
    
    return 0;
}
