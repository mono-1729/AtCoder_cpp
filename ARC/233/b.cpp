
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
constexpr ll MOD = 998244353;
constexpr int IINF = 1001001001;
constexpr ll INF = 1LL<<60;
template<class t,class u> void chmax(t&a,u b){if(a<b)a=b;}
template<class t,class u> void chmin(t&a,u b){if(b<a)a=b;}

using mint = modint998244353;

namespace FloorSum {
    using i128 = __int128_t;

    // b > 0 に対して floor(a / b) を返す
    i128 floor_div(i128 a, i128 b) {
        assert(b > 0);
        i128 q = a / b;
        if (a % b < 0) --q;
        return q;
    }

    // n >= 0, m > 0
    // sum_{i=0}^{n-1} floor((a*i+b)/m)
    // を計算するための共通処理
    template<class Add>
    void run(ll n, ll m, ll a, ll b, Add add) {
        assert(n >= 0 && m > 0);

        i128 N = n, M = m, A = a, B = b;

        while (true) {
            i128 qa = floor_div(A, M);
            i128 qb = floor_div(B, M);

            add(N * (N - 1) / 2, qa);
            add(N, qb);

            A -= qa * M;
            B -= qb * M;

            i128 y = A * N + B;
            if (y < M) break;

            N = y / M;
            B = y % M;
            swap(M, A);
        }
    }

    // 正確な値を返す（答えが i128 に収まる場合）
    i128 floor_sum(ll n, ll m, ll a, ll b) {
        i128 res = 0;

        run(n, m, a, b, [&](i128 x, i128 y) {
            res += x * y;
        });

        return res;
    }

    // mod で割った余りを返す
    // 正確な答えが i128 に収まらなくても使用可能
    ll floor_sum_mod(ll n, ll m, ll a, ll b, ll mod) {
        assert(mod > 0);
        i128 res = 0;

        run(n, m, a, b, [&](i128 x, i128 y) {
            x %= mod;
            y %= mod;
            if (x < 0) x += mod;
            if (y < 0) y += mod;

            res = (res + x * y) % mod;
        });

        return (ll)res;
    }
}

constexpr int MAX = 1000000;
int mu[MAX + 1];

void init_mu(){
    vector<int> primes;
    vector<bool> comp(MAX + 1);
    mu[1] = 1;
    rep(i,2,MAX+1){
        if(!comp[i]){
            primes.push_back(i);
            mu[i] = -1;
        }
        for(int p : primes){
            if(1LL*i*p > MAX) break;
            comp[i*p] = true;
            if(i%p == 0){
                mu[i*p] = 0;
                break;
            }
            mu[i*p] = -mu[i];
        }
    }
}

// c >= 1, d >= 0, (n+m)c + md <= X
// を満たす整数組の個数（mod MOD）
mint count_pairs(ll X, ll n, ll m){
    ll A = n+m;
    ll L = X/A;
    if(L == 0) return 0;
    ll R = X%A;
    return mint(L) + mint(FloorSum::floor_sum_mod(L, m, A, R, MOD));
}

void solve() {
    ll N, n, m; cin >> N >> n >> m;
    if(n == 0){
        ll K = N/m;
        mint ans = 1;
        rep(g,1,K+1) {
            if(mu[g] == 0) continue;
            ll q = K/g;
            ans += mint(mu[g]) * mint(q*(q + 1)/2);
        }
        cout << ans.val() << endl;
        return;
    }
    if(n+m > N){
        cout << 1 << endl;
        return;
    }
    ll K = N/(n+m);
    mint ans = 0;
    rep(g,1,K+1) {
        if(mu[g] == 0) continue;
        ans += mint(mu[g]) * count_pairs(N/g,n,m);
    }
    ans *= 2;
    cout << ans.val() << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init_mu();
    ll t; cin >> t;
    while(t--) solve();
    return 0;
}
