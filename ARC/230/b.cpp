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

ll gcd(ll a, ll b){
    if(b == 0) return a;
    if(a%b == 0){
      return b;
    }else{
      return gcd(b, a%b);
    }
}

ll lcm(ll a, ll b){
    return a*b / gcd(a, b);
}

ll powMod(ll x, ll n, ll mod) {
    if (n == 0) return 1 % mod;
    ll val = powMod(x, n / 2, mod);
    val *= val;
    val %= mod;
    if (n % 2 == 1) val *= x;
    return val % mod;
}

void solve(){
    ll n; cin >> n;
    vector<ll> x(n), y(n), a(n), b(n);
    rep(i,0,n) cin >> x[i];
    rep(i,0,n) cin >> y[i];
    rep(i,0,n) cin >> a[i];
    rep(i,0,n) cin >> b[i];
    vector<ll> l(n), r(n);
    rep(i,0,n) l[i] = r[i] = b[i];
    vector<tuple<string,ll,ll>> ans;
    auto g = [&](ll i, ll j) -> ll {
        ll f = 1;
        rep(k,i,j) if(r[k] < x[j-i-1]) f = 0;
        if(!f) return 0;
        f = 0;
        rep(k,i,j) if(l[k] <= x[j-i-1] && l[k] != -INF){
            f = 1;
            l[k] = -INF;
        }
        if(f) ans.push_back({"chmax",i+1,j});
        return f;
    };
    auto h = [&](ll i, ll j) -> ll {
        ll f = 1;
        rep(k,i,j) if(l[k] > y[j-i-1]) f = 0;
        if(!f) return 0;
        f = 0;
        rep(k,i,j) if(r[k] >= y[j-i-1] && r[k] != INF){
            f = 1;
            r[k] = INF;
        }
        if(f) ans.push_back({"chmin",i+1,j});
        return f;
    };
    while(true){
        ll f = 0;
        rep(i,0,n)rep(j,i+1,n+1) f |= g(i,j);
        rep(i,0,n)rep(j,i+1,n+1) f |= h(i,j);
        if(!f) break;
    }
    ll f = 1;
    rep(i,0,n) if(!inr(l[i],a[i],r[i]+1)) f = 0;
    if(f){
        reverse(all(ans));
        cout << ans.size() << endl;
        for(auto [t,i,j]: ans) cout << t << " " << i << " " << j << endl;
    }
    else cout << -1 << endl;
}

int main() {
    ll t; cin >> t;
    while(t--) solve();
    return 0;
}