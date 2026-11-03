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
    ll n = s.size();
    ll k; cin >> k;
    chmin(k,n);
    vector<pll> p;
    {
        ll l = 0;
        while(l < n){
            ll r = l+1;
            if(s[l] == '0'){
                p.emplace_back(0,1);
                l = r;
                continue;
            }
            while(r < n && s[r] == '1') r++;
            p.emplace_back(1,r-l);
            l = r;
        }
    }
    vector<vector<mint>> dp0(k+1,vector<mint>(k+1,0)), dp1(k+1,vector<mint>(k+1,0));
    auto calc0 = [&](){
        vector<vector<mint>> ndp0(k+1,vector<mint>(k+1,0));
        rep(i,0,k+1)rep(j,0,k+1) ndp0[i][j] += dp1[i][j];
        rep(j,0,k+1){
            mint sum = 0;
            rrep(i,k,0){
                sum += dp0[i][j];
                ndp0[i][j] += sum;
            }
        }
        swap(dp0,ndp0);
        rep(i,0,k+1)rep(j,0,k+1) dp1[i][j] = 0;
    };
    auto calc1 = [&](ll c){
        vector<vector<mint>> ndp0(k+1,vector<mint>(k+1,0)), ndp1(k+1,vector<mint>(k+1,0));
        rep(i,0,k+1)rep(j,0,k+1){
            ndp0[i][j] += dp0[i][j];
        }
        rep(i,0,k)rep(j,0,k){
            if(dp0[i][j] == 0) continue;
            rep(m,1,c+1){
                if(j+m > k) break;
                ndp1[i+m][j+m] += dp0[i][j];
            }
        }
        swap(dp0,ndp0);
        swap(dp1,ndp1);
    };
    dp0[0][0] = 1;
    while(!p.empty()){
        if(p.back().first == 1){
            cerr << 1 << endl;
            calc1(p.back().second);
            p.pop_back();
            rep(i,0,k+1)rep(j,0,k+1) dp0[i][j] += dp1[i][j], dp1[i][j] = 0;
        }else if(p.size() < 2 || p[p.size()-2].first == 0){
            cerr << 2 << endl;
            calc0();
            p.pop_back();
        }else{
            cerr << 3 << endl;
            p.pop_back();
            calc1(p.back().second);
            calc0();
            p.pop_back();
        }
    }
    mint ans = 0;
    rep(i,0,k+1) ans += dp0[0][i];
    cout << ans.val() << endl;
    return 0;
}