#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

void dfs(vvll& nexts, vvll& top20, vll& x, ll now, ll nprev=-1){
	multiset<ll> m;
	m.insert(x[now]);
	for(ll nxt: nexts[now]) if(nxt != nprev) {
		dfs(nexts, top20, x, nxt, now);
		for(ll t: top20[nxt]){
			m.insert(t);
			if(m.size() > 20) m.erase(m.begin());
		}
	}
	for(ll t: m) top20[now].pb(t);
	reverse(all(top20[now]));
}

int main(){
	cinll(n, q);
	cinvll(x, n);
	
	cing_ud_uw(nexts, edges, eidx, n, n-1);

	vvll top20(n);
	dfs(nexts, top20, x, 0);

	while(q--){
		cinll(v,k);
		v--; k--;
		cout << top20[v][k] << endl;
	}
	return 0;
}