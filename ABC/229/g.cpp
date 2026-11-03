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
    string s; cin >> s;
    ll k; cin >> k;
    ll n = s.size();
    vector<ll> sumd(n+1),sumy(n+1);
    rep(i,0,n) sumd[i+1] = sumd[i]+(s[i] == '.');
    rep(i,0,n) sumy[i+1] = sumy[i]+(s[i] == 'Y');
    ll l = 0, m = l, r = 0, c = 0, yc = 0;
    ll ans = 0;
    auto sub = [&]() -> void {
        while(m < r){
            if(s[m] == 'Y' || (sumy[r]-sumy[m]) >= (sumy[m]-sumy[l])) m++;
            else break;
        }
    };
    auto lp = [&]() -> void {
        char x = s[l];
        l++;
        if(x == 'Y'){
            yc--;
            c -= sumd[m]-sumd[l];
        }
        sub();
    };
    auto rp = [&]() -> void {
        char x = s[r];
        r++;
        if(x == 'Y'){
            yc++;
            c += sumd[r]-sumd[m];
        }
        sub();
    };
    while(l < n){
        if(r == l) rp();
        while(true){
            if(c > k) break;
            chmax(ans,yc);
            if(r == n) break;
            rp();
        }
        lp();
    }
    cout << ans << endl;
    return 0;
}