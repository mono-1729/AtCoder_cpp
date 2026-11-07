#include <bits/stdc++.h>
// https://github.com/mono-1729/AtCoder_cpp/blob/main/library/math/%E3%83%A9%E3%82%B0%E3%83%A9%E3%83%B3%E3%82%B8%E3%83%A5%E8%A3%9C%E9%96%93.cpp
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