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

ll maxnum=500005;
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

struct term{
    ll p, q;
    mint c;
};

struct node{
    ll p, q;
    vector<mint> h;
};

vector<term> terms;

vector<mint> sub(ll x, ll y, vector<mint>& h){
    if(x+y == 0) return h;
    vector<mint> v(x+y+1);
    rep(i,0,y+1) v[i+x] = nCr(y,i);
    return convolution(v,h);
}


node solve(ll l, ll r){
    if(r-l == 1){
        auto [p,q,c] = terms[l];
        return {p,q,{c}};
    }
    ll m = (l+r)/2;
    node ln = solve(l,m), rn = solve(m,r);
    ll np = min(ln.p, rn.p), nq = min(ln.q, rn.q);
    vector<mint> lh = sub(ln.p-np,ln.q-nq,ln.h), rh = sub(rn.p-np,rn.q-nq,rn.h);
    vector<mint> nh(max((ll)lh.size(),(ll)rh.size()));
    rep(i,0,lh.size()) nh[i] += lh[i];
    rep(i,0,rh.size()) nh[i] += rh[i];
    return {np,nq,nh};
}

int main() {
    init_fac();
    ll n; cin >> n;
    vector<pll> events(2*n);
    rep(i,0,n){
        ll a, b; cin >> a >> b;
        events[2*i] = {a,0};
        events[2*i+1] = {b,1};
    }
    sort(all(events));
    vector<mint> pow2(n+1,1);
    rep(i,0,n) pow2[i+1] = pow2[i]*2;

    ll open = 0, fini = 0;
    terms.reserve(n*2);
    for(auto [v,type]: events){
        ll p = fini, q = open-(type==1);
        // cout << q << " " << n-1-q << " " << open << " " << fini << endl;
        mint c = v*pow2[n-1-q];
        terms.push_back({p,q,c});
        if(type == 0) open++;
        else{
            open--;
            fini++;
        }
    }

    node root = solve(0,2*n);
    root.h.resize(n);
    for(auto x: root.h) cout << x.val() << endl;

    return 0;
}