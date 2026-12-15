// Masking Tape  https://atcoder.jp/contests/abc477/tasks/abc477_d
// 開始 2026-12-14 16:20:18 JST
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

    ll n, q; cin >> n >> q;
    char color = 'a';
    vector<bool> block(n);
    map<int, char> capture, unlocked;
    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int x; cin >> x;
            x--;
            if (!block[x]) {
                capture[x] = unlocked.contains(x) ? unlocked[x] : color;
                block[x] = true;
            } else {
                unlocked[x] = capture[x];
                capture.erase(x);
                block[x] = false;
            }
        }
        if (t == 2) {
            char c; cin >> c;
            color = c;
            unlocked.clear();
        }
    }

    rep(i, n) {
        if (capture.contains(i)) cout << capture[i];
        else if (unlocked.contains(i)) cout << unlocked[i];
        else cout << color;
    }
    cout << endl;

    return 0;
}
