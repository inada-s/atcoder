// Alphametic Prime  https://atcoder.jp/contests/abc475/tasks/abc475_d
// 開始 2026-12-14 08:21:09 JST
#include <bits/stdc++.h>
// #include <atcoder/all>
using namespace std;
using ll = long long;
#define rep(i, n) for (int i = 0; i < (int)(n); i++)
#define rrep(i, n) for (int i = (int)(n) - 1; i >= 0; i--)

// エラトステネスの篩。N 以下の素数判定、素数リスト、最小素因数 (spf) による高速な素因数分解
struct Eratos {
    int n;
    vector<int> spf;     // spf[x] = x の最小素因数 (x が素数なら x 自身、spf[0] = spf[1] = 0)
    vector<int> primes;  // 昇順
    Eratos(int n) : n(n), spf(n + 1, 0) {
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
                for (ll j = (ll)i * i; j <= n; j += i)
                    if (spf[j] == 0) spf[j] = i;
            }
        }
    }
    bool is_prime(int x) const { return x >= 2 && spf[x] == x; }
    // 素因数分解 {素数, 指数} 昇順。x <= N なら表を引くだけ O(log x)、N < x <= N^2 なら素数で試し割り O(√x / log √x)
    vector<pair<ll, int>> soinsuu(ll x) const {
        vector<pair<ll, int>> res;
        for (int p : primes) {
            if (x <= n || (ll)p * p > x) break;  // 表で引ける範囲に入った / 残りは素数
            if (x % p) continue;
            int e = 0;
            while (x % p == 0) x /= p, e++;
            res.emplace_back(p, e);
        }
        if (x > n) {  // 残りが N より大きい素数
            res.emplace_back(x, 1);
            return res;
        }
        while (x > 1) {
            int p = spf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            res.emplace_back(p, e);
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    string s;
    cin >> s;
    int w = s.size();

    if (w==1) {
        cout << "2" << endl;
        return 0;
    }

    Eratos er(10000000);
    // cout << er.primes.back() << endl;

    map<char, ll> mp;
    set<int> used;
    auto dfs = [&](this auto&& dfs, ll d) -> void {
        if (d == w) {
            ll v = 0;
            rep(i, w) v = v * 10 + mp[s[i]];
            if (er.is_prime(v)) {
                cout << v << endl;
                exit(0);
            }
            return;
        }

        if (mp.contains(s[d])) {
            dfs(d+1);
        } else {
            rep(i, 10) {
                if (d == 0 && i == 0) continue;
                if (!used.contains(i)) {
                    used.insert(i);
                    mp[s[d]] = i;
                    dfs(d+1);
                    mp.erase(s[d]);
                    used.erase(i);
                }
            }
        }
    };
    dfs(0);
    cout << -1 << endl;
    return 0;
}
