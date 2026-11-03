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

int main() {
    ll n; cin >> n;
    ll ma = 0;
    mint div2 = (mint)1/2;
    vector<pll> a(n);
    vector<mint> dv(n+1,1), inv(2*n+1);
    rep(i,0,n) dv[i+1] = dv[i]*div2;
    rep(i,1,2*n+1) inv[i] = (mint)1/i;
    rep(i,0,n){
        ll x, y; cin >> x >> y;
        a[i] = {x,y};
        chmax(ma,max(x,y));
    }
    map<tuple<ll,ll,ll>,mint> mp;
    auto calc = [&](ll id, ll p1, ll p2, ll num, vector<mint> vs) -> mint {
        if(mp.count({p1,p2,num})) return mp[{p1,p2,num}];
        queue<vector<mint>> q;
        q.push(vs);
        rep(i,0,n){
            if(i == id) continue;
            ll m1 = max(a[i].first,a[i].second), m2 = min(a[i].first,a[i].second);
            if(m1 == num && m2 == num) return mp[{p1,p2,num}] = 0;
            if(m1 == num && m2 == num-1) q.push({0,0,div2});
            if(m1 == num-1 && m2 == num-1) q.push({0,1});
            if(m1 == num && m2 < num-1) q.push({0,div2});
            if(m1 == num-1 && m2 < num-1) q.push({div2,div2});
        }
        while(q.size() > 1){
            vector<mint> v = q.front();q.pop();
            q.push(convolution(v,q.front()));
            q.pop();
        }
        mint res = 0;
        vector<mint> v = q.front();
        rep(i,1,v.size()) res += v[i]*inv[i];
        return mp[{p1,p2,num}] = res;
    };
    rep(i,0,n){
        auto [x,y] = a[i];
        ll p1 = x == ma ? 0 : (x == ma-1 ? 1 : 2);
        ll p2 = y == ma ? 0 : (y == ma-1 ? 1 : 2);
        rep(_,0,2){
            mint ans = 0;
            if(x >= ma-1){
                vector<mint> vs;
                if(x+1 == y) vs = {0,0,div2};
                else vs = {0,div2};
                ans += calc(i,p1,p2,x+1,vs);
            }
            if(x == ma && y < x){
                vector<mint> vs;
                if(x == y+1) vs = {0,0,div2};
                else vs = {0,div2};
                ans += calc(i,p1,p2,x,vs);
            }
            cout << ans.val() << " ";
            swap(x,y);
            swap(p1,p2);
        }
    }
    cout << endl;
    return 0;
}