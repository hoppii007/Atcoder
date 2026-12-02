#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/tree/rerooting_tree_dp.cpp"
#include "library/tree/tree_depth.cpp"

ll op_sum(ll a, ll b){ return a + b; }
ll e_sum(){ return 0; }
using sum_monoid = monoid<ll, op_sum, e_sum>;

void set_subtree_size(vvll& nexts, vll& ret, ll now, ll prev){
	ret[now] = 1;
	for(ll nxt: nexts[now]) if(nxt != prev){
		set_subtree_size(nexts, ret, nxt, now);
		ret[now] += ret[nxt];
	}
}
vll subtree_size(vvll& nexts, ll root){
	vll ret(nexts.size());
	ret[root] = nexts.size();
	set_subtree_size(nexts, ret, root, -1);
	return ret;
}

ll agg(ll v, ll acc){
	return v+acc;
}
ll apply_edge(ll e, ll acc){
	return acc+e;
}

int main(){
	cinll(n);
	vvll nexts(n);
	map<pll,ll> idx;
	rep(i, n-1){
		cinll(u,v);
		u--; v--;
		idx[{u,v}] = i+1;
		idx[{v,u}] = i+1;
		nexts[u].pb(v);
		nexts[v].pb(u);
	}
	vll subtree = subtree_size(nexts, 0);
	vll depth = tree_depth(nexts, 0);
	map<pll,ll> flow;
	rep(i, n){
		for(ll nxt: nexts[i]){
			if(depth[i] > depth[nxt]) continue;
			if(subtree[nxt] > (n-subtree[nxt])) {
				flow[{nxt,i}] = idx[{nxt,i}];
				flow[{i,nxt}] = 0;
			}
			else {
				flow[{i,nxt}] = idx[{i,nxt}];
				flow[{nxt,i}] = 0;
			}
		}
	}
	
	rerooting_tree_dp<sum_monoid> rd(nexts, vll(n,0), flow, agg, apply_edge);
	rep(i, n) cout << rd.root_dp[i] << endl;
	
	return 0;
}