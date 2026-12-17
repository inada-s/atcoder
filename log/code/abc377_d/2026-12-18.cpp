// Many Segments 2  https://atcoder.jp/contests/abc377/tasks/abc377_d
// 開始 2026-12-18 00:55:03 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    // imos法でLRを1次元にプロットする
    // 連続した0の個数を数えて kとすると k*(k-1)/2 をansに足す
    // l = r のケースがうまくいかない
    // 別方針
    // 尺取り法
    // l = r = 1からスタート
    // rをできる限り右に進める k = r-l+1 として ans += k(k+1)/2
    // rがこれ以上右に行けなくなったらlを右にすすめる
    // 
    // 別方針
    // 各iについて jがどこまで右側に行けるかという尺取り法でいけないか
    // iを固定してjがokかどうかをlog時間で判定できるか?

    ll N, M;
    cin >> N >> M;
    vector<pair<ll,ll>> P(N);
    rep(i,N) cin >> P[i].first >> P[i].second;
    sort(P.begin(), P.end(), [](auto& a, auto& b) { return a.second < b.second; });
    ll ans = 0;
    ll l = 1, r = 1;
    int i = 0;
    while (i < N) {
        r = P[i].second;
        ll k = r - l;
        ans += k * (k + 1) / 2;
        l = max(l, P[i].first + 1);
        r = max(r, l);
        cerr << l << " " << r << endl;
        i++;
    }
    r = M + 1;
    ll k = r - l;
    ans += k * (k + 1) / 2;
    cout << ans << endl;

    return 0;
}
