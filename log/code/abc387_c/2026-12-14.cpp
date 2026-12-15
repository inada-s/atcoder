// Snake Numbers  https://atcoder.jp/contests/abc387/tasks/abc387_c
// 開始 2026-12-14 03:04:02 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)

// [0, k) の蛇数の個数を求める関数を f(k) とする
// 求める答えは f(R) - f(L-1)
// 
// 桁数 w, 最上位桁の数値が aの時 作れる蛇数は a^w 通り
// gを使って計算できるところはする
// w = width(k), a = kの最上位桁 のところだけ個別に計算する
// 1桁ずつにバラシて、 min(a, k[i]) をかけていけばよさそう

// 97:
// 10
// 20 21
// 30 31 32
// 40 41 42 43
// 50 51 52 53 54
// 60 61 62 63 64 65
// 70 71 72 73 74 75 76
// 80 81 82 83 84 85 86 87
// 90 91 92 93 94 95 96 97
// -> 44

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    auto powaw = [](ll a, ll w) {
        ll x = 1;
        rep(i, w) x *= a;
        return x;
    };

    auto arr10 = [](ll x) -> vector<ll> {
        vector<ll> a;
        while (x) {
            a.push_back(x % 10);
            x /= 10;
        }
        reverse(a.begin(), a.end());
        return a;
    };

    auto f = [&](ll x) -> ll {
        auto X = arr10(x);
        ll ans = 0;
        if (X.size() < 2) return 0;
        for (int w = 2; w <= X.size(); w++) {
            for (int a = 1; a <= (w == X.size() ? X[0] : 9); a++) {
                if (w == X.size() && a == X[0]) {
                    ll ansx = 0;
                    bool broken = false;
                    rep(k, X.size()) {
                        if (k == 0) continue;
                        ansx += min(X[k], X[0]) * powaw(X[0], X.size() - 1 - k);
                        if (X[k] >= X[0]) {
                            broken = true;
                            break;
                        }
                    }
                    if (!broken) ansx++;
                    ans += ansx;
                } else {
                    ans += powaw(a, w - 1);
                }
            }
        }
        return ans;
    };

    ll R, L; cin >> L >> R;
    cout << f(R) - f(L-1) << endl;
    return 0;
}
