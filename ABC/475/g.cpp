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

// 0ならば素数, 0でないなら最⼩の素因数
// 素因数分解や素因数の数も求めることが可能
ll max_num=1005;
vector<ll> erat(max_num);
void init_e(){
    rep(i, 2, sqrt((double)max_num-1)){
        if(erat[i] == 0){
            for(ll j = i*i; j <= max_num-1; j += i){
                if(erat[j] == 0) erat[j] = i;
            }
        }
    }
}

vector<ll> prime, cnt;
ll m;

void solve(){
    ll n, d; cin >> n >> d;
    cnt = vector<ll>(m,0);
    rep(i,0,m){
        ll x = d;
        while(x%prime[i] == 0){
            cnt[i]++;
            x /= prime[i];
        }
    }
    ll ans = 0, res = -1;
    auto calc = [&](auto calc, ll now, ll ma, ll id, ll yaku, ll f) -> void {
        if(n/prime[id] < now){
            if(now%d != 0 && ans < yaku){
                ans = yaku;
                res = now;
            }
            return;
        }
        ll next = now*prime[id];
        if(!f && cnt[id] > 0) calc(calc,now,ma,id+1,yaku,1);
        rep(i,1,ma+1){
            calc(calc,next,f?i:ma,id+1,yaku*(i+1),f|(i < cnt[id]));
            if(n/prime[id] < next) break;
            next *= prime[id];
        }
    };
    calc(calc,1,100,0,1,0);
    cout << res << endl;
}

int main() {
    init_e();
    rep(i,2,300) if(erat[i] == 0) prime.push_back(i);
    m = prime.size();
    ll t; cin >> t;
    while(t--) solve();
    return 0;
}