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
    vector<ll> a(n+1,0), mab(n+1,-1);
    rep(i,1,n+1){
        cin >> a[i];
        rep(j,0,60) if(a[i]>>j&1) mab[i] = j;
    }
    ll b = 900;
    vector<ll> dp(b+1,INF);
    dp[0] = 0;
    rep(i,1,n+1){
        vector<ll> ndp(b+1,INF);
        vector<ll> s0(b+1,0);
        rep(j,0,b) s0[i+1] = s0[i]+ (j >= 60 || (a[i-1]>>j&1) == 0) ? 1 : 0;
        vector<vector<ll>> lcs(b+1,vector<ll>(mab[i]+2,0));
        rep(j,0,b+1)rep(k,0,mab[i]+2){
            if(j < b) chmax(lcs[j+1][k],lcs[j][k]);
            if(k < mab[i]+1) chmax(lcs[j][k+1],lcs[j][k]);
            if(j < b && k < mab[i]+1 && ((j >= 60 && (a[i]>>k&1) == 0) || (j < 60 && (a[i-1]>>j&1) == (a[i]>>k&1)))) chmax(lcs[j+1][k+1],lcs[j][k]+1);
        }
        rep(j,0,b+1){
            // if(dp[j] == INF) continue;
            rep(k,j,b+1){
                if(dp[k] == INF) continue;
                // cout << min(b,mab[i]+1+(k-j)) << " " << k << " " << i << " " << mab[i]+1
                chmin(ndp[min(b,mab[i]+1+(k-j-__builtin_popcountll(a[i-1]>>min(60LL,j))))],dp[k]+mab[i]+1-lcs[j][mab[i]+1]);
            }
        }
        swap(dp,ndp);
    }
    ll ans = INF;
    rep(i,mab[n]+1,(ll)dp.size()) chmin(ans,dp[i]);
    cout << ans << endl;
}

int main() {
    ll t; cin >> t;
    while(t--) solve();
    return 0;
}