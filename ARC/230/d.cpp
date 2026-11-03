#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#include <stdlib.h>
#include <atcoder/all>
using namespace atcoder;
using namespace std;
#define rep(i, a, n) for(ll i = a; i < n; i++)
#define rrep(i, a, n) for(ll i = a; i >= n; i--)
#define inr(l, x, r) (l <= x && x < r)
#define ll long long
#define ld long double
#define pii pair<int, int>
#define pll pair<ll, ll>
#define all(x) (x).begin(), (x).end()
//constexpr ll MOD = 1000000007;
constexpr ll MOD = 998244353;
constexpr int IINF = 1001001001;
constexpr ll INF = 1LL<<60;
template<class t,class u> void chmax(t&a,u b){if(a<b)a=b;}
template<class t,class u> void chmin(t&a,u b){if(b<a)a=b;}

using mint = modint998244353;

namespace poly {

// 点 (0, y[0]), (1, y[1]), ..., (n, y[n]) を通る多項式を補間する。
// 計算量：構築 O(n)、1点での評価 O(n)。使用メモリ：O(n)。
// 前提：法が素数であり、n < MOD であること。
template<class Mint>
struct LagrangeConsecutive {
    std::vector<Mint> y, ifact;

    explicit LagrangeConsecutive(const std::vector<Mint>& values) : y(values) {
        assert(!y.empty());
        int n = (int)y.size() - 1;
        assert(n < (int)Mint::mod());

        std::vector<Mint> fact(n + 1);
        fact[0] = 1;
        for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i;
        ifact.resize(n + 1);
        ifact[n] = fact[n].inv();
        for (int i = n; i >= 1; --i) ifact[i - 1] = ifact[i] * i;
    }

    // 補間多項式の x における値を返す。
    // x が既知の点なら直接返し、それ以外では前後からの積を用いて O(n) で計算する。
    Mint eval(Mint x) const {
        int n = (int)y.size() - 1;
        if (x.val() <= (unsigned)n) return y[x.val()];

        // suffix[i] = (x-i)(x-(i+1))... (x-n)
        std::vector<Mint> suffix(n + 2);
        suffix[n + 1] = 1;
        for (int i = n; i >= 0; --i) {
            suffix[i] = suffix[i + 1] * (x - Mint(i));
        }

        // prefix = (x-0)(x-1)...(x-(i-1)) を順に更新する。
        Mint prefix = 1, ans = 0;
        for (int i = 0; i <= n; ++i) {
            Mint term = y[i] * prefix * suffix[i + 1] * ifact[i] * ifact[n - i];
            if ((n - i) & 1) term = -term;
            ans += term;
            prefix *= x - Mint(i);
        }
        return ans;
    }

    Mint operator()(Mint x) const { return eval(x); }
};

// x 座標が任意の相異なる点 (xs[i], ys[i]) を通る多項式を補間する。
// 計算量：O(n^2 + n log MOD)。追加メモリ：O(n)。
// 前提：法が素数であり、xs[i] が MOD を法としてすべて異なること。
template<class Mint>
Mint lagrange_general(const std::vector<Mint>& xs,
                      const std::vector<Mint>& ys, Mint x) {
    int n = (int)xs.size();
    assert(n > 0 && (int)ys.size() == n);
    for (int i = 0; i < n; ++i) {
        if (x == xs[i]) return ys[i];
    }
    std::vector<Mint> denom(n, 1);
    Mint product = 1;
    for (int i = 0; i < n; ++i) {
        product *= x - xs[i];
        for (int j = 0; j < n; ++j) {
            if (i != j) denom[i] *= xs[i] - xs[j];
        }
        assert(denom[i] != Mint(0));
    }
    Mint ans = 0;
    for (int i = 0; i < n; ++i) {
        ans += ys[i] / (denom[i] * (x - xs[i]));
    }
    return ans * product;
}

} 

ll maxnum=200005;
vector<ll> fac(maxnum), inv(maxnum), finv(maxnum);
void init_fac(){
    fac[0] = fac[1] = 1;
    inv[1] = 1;
    finv[0] = finv[1] = 1;
    rep(i, 2, maxnum){
        fac[i] = fac[i-1]*i%MOD;
        inv[i] = MOD-MOD/i*inv[MOD%i]%MOD;
        finv[i] = finv[i-1]*inv[i]%MOD;
    }
}
ll nCr(ll n, ll r){
    if(n < 0 or n-r < 0 or r < 0) return 0;
    return fac[n]*(finv[n-r]*finv[r]%MOD)%MOD;
}
ll nHr(ll n, ll r){
    return nCr(n+r-1, r);
}

int main() {
    init_fac();
    ll h, w, m; cin >> h >> w >> m;
    ll d = h*w;
    ll limit = min(m,d);
    vector<mint> powm(h*w+1,1);
    rep(i,1,h*w+1) powm[i] = powm[i-1]*m;

    // F(k) = sum_{t=1}^k f(t)
    vector<mint> F(limit+1);
    rep(k,1,limit+1){
        mint ans = 0;
        vector<mint> powk(h+1,1), powmk(h+1,1);
        rep(i,1,h+1){
            powk[i] = powk[i-1]*k;
            powmk[i] = powmk[i-1]*(m-k+1);
        }
        rep(i,1,h+1){
            mint a = powk[i]*powm[h-i];
            mint b = powmk[h-i];
            mint term = (a-b).pow(w)-a.pow(w);
            if(i%2) term = -term;
            ans += mint(nCr(h,i))*term;
        }
        F[k] = F[k-1]+ans;
    }

    if(m <= d) cout << F[m].val() << endl;
    else{
        poly::LagrangeConsecutive<mint> P(F);
        cout << P.eval(m).val() << endl;
    }
    return 0;
}