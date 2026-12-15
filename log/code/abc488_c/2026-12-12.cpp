// Swap to Gather 2  https://atcoder.jp/contests/abc488/tasks/abc488_c
// 開始 2026-12-12 21:08:36 JST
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

    int n;
    string s;
    cin >> n >> s;

    int cnt1 = count_if(s.begin(), s.end(), [](char c) { return c == '1'; });
    vector<int> S(n + 1);
    rep(i, n) S[i + 1] = S[i] + (s[i] == '0');

    int ans = 1 << 30;
    rep(l, n) {
        int r = l + cnt1;
        if (r < n+1) {
            ans = min(ans, S[r] - S[l]);
        }
    }
    cout << ans << endl;

    return 0;
}
