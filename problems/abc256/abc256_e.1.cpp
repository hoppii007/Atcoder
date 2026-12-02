#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/graph/topological_sort.cpp"
#include "library/graph/split_connected_graph.cpp"
#include "library/graph/scc.cpp"

int main(){
	cinll(n);
	vvll nexts(n);
	rep(i, n){
		cinll(x);
		x--;
		nexts[i].pb(x);
	}
	vll idx = scc(nexts);
	vll cnt(n);
	rep(i, n) cnt[idx[i]]++;
	vll ans(n, inf);
	cinvll(c, n);
	rep(i, n){
		if(cnt[idx[i]] > 1) chmin(ans[idx[i]], c[i]);
	}
	ll total = 0;
	rep(i, n) if(ans[i] != inf) total += ans[i];
	cout << total << endl;
	return 0;
}