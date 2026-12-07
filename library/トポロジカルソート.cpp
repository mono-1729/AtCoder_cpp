#include <bits/stdc++.h>
#include <unordered_map>
#include <stdlib.h>
#include <boost/multiprecision/cpp_int.hpp>
#include <atcoder/all>
using namespace atcoder;
using namespace boost::multiprecision;
using namespace std;
#define rep(i, a, n) for(ll i = a; i < n; i++)
#define rrep(i, a, n) for(ll i = a; i >= n; i--)
#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
//constexpr ll MOD = 1000000007;
constexpr ll MOD = 998244353;
constexpr int IINF = 1001001001;
constexpr ll INF = 1LL<<60;
template<class t,class u> void chmax(t&a,u b){if(a<b)a=b;}
template<class t,class u> void chmin(t&a,u b){if(b<a)a=b;}

using mint = modint998244353;
// https://github.com/mono-1729/AtCoder_cpp/blob/main/library/%E3%83%88%E3%83%9D%E3%83%AD%E3%82%B8%E3%82%AB%E3%83%AB%E3%82%BD%E3%83%BC%E3%83%88.cpp
class tsort {
public:
	ll V;
	vector<vector<ll> > G;
	vector<ll> deg,res;
	tsort(ll node_size) : V(node_size), G(V), deg(V, 0){}
	void add_edge(ll from,ll to){
		G[from].push_back(to);
		deg[to]++;
	}
	vector<ll> solve() {
		queue<ll> que;
		for(ll i = 0; i < V; i++){
			if(deg[i] == 0){
				que.push(i);
			}
		}
		while(!que.empty()){
			ll p = que.front();
			que.pop();
			res.push_back(p);
			for(ll v : G[p]){
				if(--deg[v] == 0){
					que.push(v);
				}
			}
		}
		return res;
	}
};