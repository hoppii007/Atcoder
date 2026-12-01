#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/Graph/bfs01.cpp"

ll to_idx(ll n, ll i, ll j){
	return i*n+j;
}
int solve(){
	cinll(n,m);
	cinvll(c, n);
	cin_undirected_graph(g, n, m);
	vvpll nexts(n*n);
	rep(i,n) rep(j, n){
		for(ll ni: g[i]) for(ll nj: g[j]){
			if(c[ni] != c[nj]) nexts[to_idx(n,i,j)].pb({1LL,to_idx(n,ni,nj)});
		}
	}
	vll d = bfs01(nexts,{to_idx(n,0,n-1)});
	if(d[to_idx(n,n-1,0)] == inf) cout << -1 << endl;
	else cout << d[to_idx(n,n-1,0)] << endl;
	return 0;
}

int main(){
	cinll(t);
	while(t--) solve();
	return 0;
}