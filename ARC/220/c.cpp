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
    ll n, m, k; cin >> n >> m >> k;
    vector<ll> a(n);
    rep(i,0,n) cin >> a[i];
    priority_queue<ll> pq;
    ll now = 0;
    pq.push(0);
    rep(i,0,n){
        ll p = a[i] == 0 ? 0 : m-a[i];
        if(now >= p){
            pq.push(now-p);
            now = p;
            a[i] = 0;
        }else{
            ll x = pq.top();
            // cout << i << " " << p << " " << now << " " << x << " " << k << endl;
            if(p-now > m-x && k >= m-x){
                a[i] = 0;
                k -= m-x;
                pq.pop();
                pq.push(now+m-p);
                now = p;
            }else if(k >= p-now){
                k -= p-now;
                a[i] = 0;
                now = p;
            }else now = 0;
        }
    }
    for(auto x: a) cout << x << " ";
    cout << endl;
}

int main() {
    ll t; cin >> t;
    while(t--) solve();
    return 0;
}