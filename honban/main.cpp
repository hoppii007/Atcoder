#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/tree/rerooting_tree_dp.cpp"
#include "library/tree/tree_depth.cpp"
#include "library/tree/subtree_size.cpp"

ll op_sum(ll a, ll b){ return a + b; }
ll e_sum(){ return 0; }
using sum_monoid = monoid<ll, op_sum, e_sum>;


ll agg(ll v, ll acc){
	return v+acc;
}
ll apply_edge(ll e, ll acc){
	return acc+e;
}

int main(){
	cinll(n);
	cing_ud_uw(nexts, edges, eidx, n, n-1);
	vll subtree = subtree_size(nexts, 0);
	vll depth = tree_depth(nexts, 0);
	map<pll,ll> flow;
	rep(i, n){
		for(ll nxt: nexts[i]){
			if(depth[i] > depth[nxt]) continue;
			if(subtree[nxt] > (n-subtree[nxt])) {
				flow[{nxt,i}] = eidx[{nxt,i}]+1;
				flow[{i,nxt}] = 0;
			}
			else {
				flow[{i,nxt}] = eidx[{i,nxt}]+1;
				flow[{nxt,i}] = 0;
			}
		}
	}
	
	rerooting_tree_dp<sum_monoid> rd(nexts, vll(n,0), flow, agg, apply_edge);
	rep(i, n) cout << rd.root_dp[i] << endl;
	
	return 0;
}